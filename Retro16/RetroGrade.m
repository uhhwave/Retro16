#import "RetroGrade.h"
#import <CoreImage/CoreImage.h>
#import <ImageIO/ImageIO.h>

static CIContext *RetroCIContext(void) {
    static CIContext *ctx;
    static dispatch_once_t once;
    dispatch_once(&once, ^{
        ctx = [CIContext contextWithOptions:@{ kCIContextUseSoftwareProcessor : @NO,
                                               kCIContextWorkingColorSpace : [NSNull null] }];
    });
    return ctx;
}

static CIImage *RetroApplyLook(CIImage *input, double strength, double warmth, double grain) {
    strength = fmin(fmax(strength, 0.0), 1.5);
    warmth = fmin(fmax(warmth, 0.0), 1.5);
    grain = fmin(fmax(grain, 0.0), 1.5);
    if (strength <= 0.001) return input;

    CIImage *img = input;

    // H9-era local tone mapping approximation: lifted black point, gentle S-curve,
    // harder highlight clipping than the A13/H12 CLTM12 curve.
    CIFilter *curve = [CIFilter filterWithName:@"CIToneCurve"];
    if (curve) {
        [curve setValue:img forKey:kCIInputImageKey];
        [curve setValue:[CIVector vectorWithX:0.0  Y:0.012 * strength] forKey:@"inputPoint0"];
        [curve setValue:[CIVector vectorWithX:0.25 Y:0.25 - 0.012 * strength] forKey:@"inputPoint1"];
        [curve setValue:[CIVector vectorWithX:0.5  Y:0.5] forKey:@"inputPoint2"];
        [curve setValue:[CIVector vectorWithX:0.75 Y:0.75 + 0.008 * strength] forKey:@"inputPoint3"];
        [curve setValue:[CIVector vectorWithX:1.0  Y:1.0 - 0.025 * strength] forKey:@"inputPoint4"];
        img = curve.outputImage ?: img;
    }

    // Classic warm white balance, tiny channel lift.
    CIFilter *matrix = [CIFilter filterWithName:@"CIColorMatrix"];
    if (matrix) {
        [matrix setValue:img forKey:kCIInputImageKey];
        [matrix setValue:[CIVector vectorWithX:1.0 + 0.030 * strength * warmth Y:0 Z:0 W:0] forKey:@"inputRVector"];
        [matrix setValue:[CIVector vectorWithX:0 Y:1.0 + 0.005 * strength * warmth Z:0 W:0] forKey:@"inputGVector"];
        [matrix setValue:[CIVector vectorWithX:0 Y:0 Z:1.0 - 0.040 * strength * warmth W:0] forKey:@"inputBVector"];
        [matrix setValue:[CIVector vectorWithX:0 Y:0 Z:0 W:1.0] forKey:@"inputAVector"];
        [matrix setValue:[CIVector vectorWithX:0.006 * strength Y:0.004 * strength Z:0.002 * strength W:0] forKey:@"inputBiasVector"];
        img = matrix.outputImage ?: img;
    }

    CIFilter *controls = [CIFilter filterWithName:@"CIColorControls"];
    if (controls) {
        [controls setValue:img forKey:kCIInputImageKey];
        [controls setValue:@(1.0 + 0.035 * strength) forKey:kCIInputSaturationKey];
        [controls setValue:@(1.0 + 0.030 * strength) forKey:kCIInputContrastKey];
        [controls setValue:@(-0.004 * strength) forKey:kCIInputBrightnessKey];
        img = controls.outputImage ?: img;
    }

    // Undo A13/H12 micro-sharpening and CTF edge crunch.
    if (strength > 0.05) {
        CIFilter *blur = [CIFilter filterWithName:@"CIGaussianBlur"];
        [blur setValue:img forKey:kCIInputImageKey];
        [blur setValue:@(0.45 * strength) forKey:kCIInputRadiusKey];
        img = blur.outputImage ?: img;
    }

    // Fine monochrome-ish sensor grain, added with zero alpha change.
    if (grain > 0.001) {
        CGRect extent = [img extent];
        CIFilter *rand = [CIFilter filterWithName:@"CIRandomGenerator"];
        CIImage *noise = [[rand outputImage] imageByCroppingToRect:extent];
        double s = 0.040 * grain * strength;
        CIFilter *noiseMatrix = [CIFilter filterWithName:@"CIColorMatrix"];
        [noiseMatrix setValue:noise forKey:kCIInputImageKey];
        [noiseMatrix setValue:[CIVector vectorWithX:s Y:0 Z:0 W:0] forKey:@"inputRVector"];
        [noiseMatrix setValue:[CIVector vectorWithX:0 Y:s Z:0 W:0] forKey:@"inputGVector"];
        [noiseMatrix setValue:[CIVector vectorWithX:0 Y:0 Z:s W:0] forKey:@"inputBVector"];
        [noiseMatrix setValue:[CIVector vectorWithX:0 Y:0 Z:0 W:0] forKey:@"inputAVector"];
        [noiseMatrix setValue:[CIVector vectorWithX:-s * 0.5 Y:-s * 0.5 Z:-s * 0.5 W:0] forKey:@"inputBiasVector"];
        CIFilter *add = [CIFilter filterWithName:@"CIAdditionCompositing"];
        [add setValue:img forKey:kCIInputBackgroundImageKey];
        [add setValue:noiseMatrix.outputImage forKey:kCIInputImageKey];
        if (add.outputImage) img = add.outputImage;
    }

    return img;
}

@implementation RetroGrade

+ (CGImageRef)gradedCGImage:(CGImageRef)image
                   strength:(double)strength
                     warmth:(double)warmth
                      grain:(double)grain {
    if (!image) return NULL;
    CIImage *ci = [CIImage imageWithCGImage:image];
    CIImage *graded = RetroApplyLook(ci, strength, warmth, grain);
    CGImageRef out = [RetroCIContext() createCGImage:graded fromRect:[graded extent]];
    return out ? (CGImageRef)CFAutorelease(out) : NULL;
}

+ (NSData *)jpegDataFromImageData:(NSData *)data
                         strength:(double)strength
                           warmth:(double)warmth
                            grain:(double)grain
                          quality:(double)quality {
    if (!data || data.length == 0) return nil;

    CGImageSourceRef src = CGImageSourceCreateWithData((__bridge CFDataRef)data, NULL);
    if (!src) return nil;

    CGImageRef raw = CGImageSourceCreateImageAtIndex(src, 0, NULL);
    NSDictionary *props = (__bridge_transfer NSDictionary *)CGImageSourceCopyPropertiesAtIndex(src, 0, NULL);
    CFRelease(src);
    if (!raw) return nil;

    CGImageRef graded = [self gradedCGImage:raw strength:strength warmth:warmth grain:grain];
    CGImageRelease(raw);
    if (!graded) return nil;

    NSMutableData *out = [NSMutableData data];
    CGImageDestinationRef dest = CGImageDestinationCreateWithData((__bridge CFMutableDataRef)out,
                                                                  CFSTR("public.jpeg"), 1, NULL);
    if (!dest) {
        CFRelease(graded);
        return nil;
    }
    if (props) CGImageDestinationSetProperties(dest, (__bridge CFDictionaryRef)props);
    CGImageDestinationAddImage(dest, graded, NULL);
    BOOL ok = CGImageDestinationFinalize(dest);
    CFRelease(dest);
    CFRelease(graded);

    return ok ? out : nil;
}

@end

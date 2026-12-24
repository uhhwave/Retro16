#import <Foundation/Foundation.h>
#import <CoreGraphics/CoreGraphics.h>
#import <dlfcn.h>
#import <objc/runtime.h>
#import <substrate.h>
#import "RetroGrade.h"

static NSString *const kRetroPrefs = @"com.wave.retro16";
static NSString *const kRetroISPPrefs = @"com.wave.retro16.isp";

static BOOL RetroBool(NSString *key, BOOL fallback) {
    id value = CFBridgingRelease(CFPreferencesCopyAppValue((__bridge CFStringRef)key,
                                                           (__bridge CFStringRef)kRetroPrefs));
    return value ? [value boolValue] : fallback;
}

static double RetroDouble(NSString *key, double fallback) {
    id value = CFBridgingRelease(CFPreferencesCopyAppValue((__bridge CFStringRef)key,
                                                           (__bridge CFStringRef)kRetroPrefs));
    return value ? [value doubleValue] : fallback;
}

static double RetroPercent(NSString *key, double fallback) {
    return RetroDouble(key, fallback * 100.0) / 100.0;
}

static BOOL RetroEnabled(void) {
    return RetroBool(@"Enabled", NO);
}

// Private iOS 15.1 classes; declared locally so no private frameworks need linking.
@interface AVCapturePhoto : NSObject
- (NSData *)fileDataRepresentation;
- (CGImageRef)CGImageRepresentation;
- (BOOL)isRawPhoto;
@end

@interface AVCapturePhotoSettings : NSObject
- (void)setHDRMode:(long long)mode;
@end

@interface CAMCaptureCapabilities : NSObject
- (BOOL)isModernHDRSupported;
- (BOOL)isSmartHDRSupported;
- (BOOL)isBackSmartHDRSupported;
- (BOOL)isFrontSmartHDRSupported;
- (BOOL)isHDRSettingAllowed;
@end

static void *const kRetroGradedDataKey = &kRetroGradedDataKey;
static void *const kRetroGradedImageKey = &kRetroGradedImageKey;

%group AVFCaptureHooks

%hook AVCapturePhotoSettings
- (void)setHDRMode:(long long)mode {
    if (RetroEnabled() && RetroBool(@"ClassicHDR", YES)) {
        // 0 = HDR Off on iOS 15.1; configurable in Settings for unusual third-party apps.
        mode = (long long)RetroDouble(@"HDRModeValue", 0);
    }
    %orig(mode);
}
%end

%hook AVCapturePhoto
- (NSData *)fileDataRepresentation {
    NSData *original = %orig;
    if (!RetroEnabled() || !original || original.length == 0 || [self isRawPhoto]) {
        return original;
    }
    if (objc_getAssociatedObject(self, kRetroGradedDataKey)) {
        return original;
    }

    NSData *graded = [RetroGrade jpegDataFromImageData:original
                                             strength:RetroPercent(@"LookStrength", 0.75)
                                               warmth:RetroPercent(@"Warmth", 0.60)
                                                grain:RetroPercent(@"Grain", 0.45)
                                              quality:RetroPercent(@"JPEGQuality", 0.88)];
    if (graded) {
        objc_setAssociatedObject(self, kRetroGradedDataKey, graded, OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        return graded;
    }
    return original;
}

- (CGImageRef)CGImageRepresentation {
    CGImageRef original = %orig;
    if (!RetroEnabled() || !original || [self isRawPhoto]) {
        return original;
    }
    id cached = objc_getAssociatedObject(self, kRetroGradedImageKey);
    if (cached) {
        return (__bridge CGImageRef)cached;
    }

    CGImageRef graded = [RetroGrade gradedCGImage:original
                                         strength:RetroPercent(@"LookStrength", 0.75)
                                           warmth:RetroPercent(@"Warmth", 0.60)
                                            grain:RetroPercent(@"Grain", 0.45)];
    if (graded) {
        objc_setAssociatedObject(self, kRetroGradedImageKey, (__bridge id)graded,
                                 OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        return graded;
    }
    return original;
}
%end

%end // AVFCaptureHooks

%group CameraUIHooks

%hook CAMCaptureCapabilities
- (BOOL)isModernHDRSupported {
    return (RetroEnabled() && RetroBool(@"ClassicHDR", YES)) ? NO : %orig;
}
- (BOOL)isSmartHDRSupported {
    return (RetroEnabled() && RetroBool(@"ClassicHDR", YES)) ? NO : %orig;
}
- (BOOL)isBackSmartHDRSupported {
    return (RetroEnabled() && RetroBool(@"ClassicHDR", YES)) ? NO : %orig;
}
- (BOOL)isFrontSmartHDRSupported {
    return (RetroEnabled() && RetroBool(@"ClassicHDR", YES)) ? NO : %orig;
}
- (BOOL)isHDRSettingAllowed {
    return RetroEnabled() ? YES : %orig;
}
%end

%end // CameraUIHooks

// Opt-in H10ISP tunable overrides (from iOS 15.1 com.apple.coremedia preference keys).
// Off by default: only applied when a user sets integer values under com.wave.retro16.isp
// using a key recovered from H10ISPGetCFPreferenceNumber callers.
static SInt32 (*RetroH10ISPGetCFPreferenceNumber)(CFStringRef const, CFStringRef const, int) = NULL;

%group ISPHooks

%hookf(SInt32, RetroH10ISPGetCFPreferenceNumber, CFStringRef const key, CFStringRef const domain, int defaultValue) {
    if (RetroEnabled() && RetroBool(@"ISPOverrides", NO) && key && domain &&
        CFEqual(domain, CFSTR("com.apple.coremedia"))) {
        id override = CFBridgingRelease(CFPreferencesCopyAppValue(key,
                                            (__bridge CFStringRef)kRetroISPPrefs));
        if ([override isKindOfClass:[NSNumber class]]) {
            return [override intValue];
        }
    }
    return %orig(key, domain, defaultValue);
}

%end

%ctor {
    if (objc_getClass("AVCapturePhoto")) {
        %init(AVFCaptureHooks);
    }
    if (objc_getClass("CAMCaptureCapabilities")) {
        %init(CameraUIHooks);
    }

    const char *proc = getprogname();
    if (proc && (strcmp(proc, "mediaserverd") == 0 || strcmp(proc, "cameracaptured") == 0)) {
        const char *ispPath = "/System/Library/MediaCapture/H10ISP.mediacapture";
        void *handle = dlopen(ispPath, RTLD_NOW);
        MSImageRef image = MSGetImageByName(ispPath);
        if (image) {
            RetroH10ISPGetCFPreferenceNumber =
                (SInt32 (*)(CFStringRef const, CFStringRef const, int))
                MSFindSymbol(image, "__ZN6H10ISP27H10ISPGetCFPreferenceNumberEPK10__CFStringS2_i");
            if (RetroH10ISPGetCFPreferenceNumber) {
                %init(ISPHooks);
                NSLog(@"[Retro16] Hooked H10ISPGetCFPreferenceNumber");
            }
        }
        (void)handle;
    }
}

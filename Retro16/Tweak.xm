#import <Foundation/Foundation.h>
#import <CoreGraphics/CoreGraphics.h>
#import <dlfcn.h>
#import <objc/runtime.h>
#import <substrate.h>
#import "RetroGrade.h"
#import "RetroISP.h"

static BOOL RetroBool(NSString *key, BOOL fallback) {
    return [RetroISP boolForKey:key fallback:fallback];
}

static double RetroDouble(NSString *key, double fallback) {
    return [RetroISP doubleForKey:key fallback:fallback];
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

%ctor {
    if (objc_getClass("AVCapturePhoto")) {
        %init(AVFCaptureHooks);
    }
    if (objc_getClass("CAMCaptureCapabilities")) {
        %init(CameraUIHooks);
    }

    // applecamerad runs as mobile (verified via launchctl on iOS 15.1) and loads
    // H10ISP.mediacapture; writing com.apple.coremedia preferences from this process
    // reaches H10ISPGetCFPreferenceNumber on the next capture session without patching
    // any firmware or ISP code.
    const char *proc = getprogname();
    if (proc && strcmp(proc, "applecamerad") == 0) {
        [RetroISP syncFromPreferences];
    }
}

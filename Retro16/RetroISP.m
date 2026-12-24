#import "RetroISP.h"
#include <CoreFoundation/CoreFoundation.h>

static NSString *const kRetroPrefsDomain = @"com.wave.retro16";
static NSString *const kRetroISPOverrideDomain = @"com.wave.retro16.isp";
static NSString *const kRetroISPBackupDomain = @"com.wave.retro16.ispbackup";
static NSString *const kRetroMobilePrefsPath = @"/var/mobile/Library/Preferences/com.wave.retro16.plist";
static NSString *const kRetroMobileISPOverridePath = @"/var/mobile/Library/Preferences/com.wave.retro16.isp.plist";

@implementation RetroISP

+ (NSString *)ispDomain {
    return @"com.apple.coremedia";
}

+ (NSDictionary<NSString *, id> *)tweakPreferences {
    NSDictionary *fromFile = [NSDictionary dictionaryWithContentsOfFile:kRetroMobilePrefsPath];
    if (fromFile) {
        return fromFile;
    }
    id value = CFBridgingRelease(CFPreferencesCopyAppValue((__bridge CFStringRef)kRetroPrefsDomain,
                                                           (__bridge CFStringRef)kRetroPrefsDomain));
    return [value isKindOfClass:[NSDictionary class]] ? value : @{};
}

+ (BOOL)boolForKey:(NSString *)key fallback:(BOOL)fallback {
    id value = [[self tweakPreferences] objectForKey:key];
    return value ? [value boolValue] : fallback;
}

+ (double)doubleForKey:(NSString *)key fallback:(double)fallback {
    id value = [[self tweakPreferences] objectForKey:key];
    return value ? [value doubleValue] : fallback;
}

+ (CFPropertyListRef)copyISPValue:(NSString *)key {
    return CFPreferencesCopyValue((__bridge CFStringRef)key,
                                  (__bridge CFStringRef)[self ispDomain],
                                  kCFPreferencesCurrentUser,
                                  kCFPreferencesAnyHost);
}

+ (void)setISPValue:(nullable id)value forKey:(NSString *)key {
    CFPreferencesSetValue((__bridge CFStringRef)key,
                          value ? (__bridge CFPropertyListRef)value : NULL,
                          (__bridge CFStringRef)[self ispDomain],
                          kCFPreferencesCurrentUser,
                          kCFPreferencesAnyHost);
}

+ (NSMutableDictionary<NSString *, id> *)loadBackup {
    id saved = CFBridgingRelease(CFPreferencesCopyAppValue((__bridge CFStringRef)kRetroISPBackupDomain,
                                                           (__bridge CFStringRef)kRetroISPBackupDomain));
    return [saved isKindOfClass:[NSDictionary class]] ? [saved mutableCopy] : [NSMutableDictionary dictionary];
}

+ (void)saveBackup:(NSDictionary<NSString *, id> *)backup {
    CFPreferencesSetAppValue((__bridge CFStringRef)kRetroISPBackupDomain,
                             (__bridge CFPropertyListRef)backup,
                             (__bridge CFStringRef)kRetroISPBackupDomain);
    CFPreferencesAppSynchronize((__bridge CFStringRef)kRetroISPBackupDomain);
}

+ (NSDictionary<NSString *, id> *)desiredSettingsWithStrictLTM:(BOOL)strictLTM {
    NSMutableDictionary *settings = [NSMutableDictionary dictionary];
    // Recovered from H10ISPGetCFPreferenceNumber callers in iOS 15.1 H10ISP.mediacapture.
    // DefaultFusionMode=0 keeps the pre-Deep-Fusion single-exposure path.
    settings[@"DefaultFusionMode"] = @0;
    // Cam0HRLTM=0 avoids A13 high-resolution local tone mapping on the main rear camera.
    settings[@"Cam0HRLTM"] = @0;
    if (strictLTM) {
        settings[@"EnableLTMLuts"] = @0;
        settings[@"EnableLTMStaticCLUT"] = @0;
        settings[@"EnableLocalHist"] = @0;
    }

    NSDictionary *overrides = [NSDictionary dictionaryWithContentsOfFile:kRetroMobileISPOverridePath];
    if (overrides) {
        [settings addEntriesFromDictionary:overrides];
    }
    return settings;
}

+ (void)syncFromPreferences {
    BOOL enabled = [self boolForKey:@"Enabled" fallback:NO];
    BOOL useISP = [self boolForKey:@"ISPOverrides" fallback:NO] || enabled;
    BOOL strictLTM = [self boolForKey:@"StrictLTM" fallback:NO];
    NSDictionary *desired = useISP ? [self desiredSettingsWithStrictLTM:strictLTM] : @{};

    NSMutableDictionary *backup = [self loadBackup];
    BOOL changed = NO;

    // Revert keys that are no longer part of the desired set.
    NSMutableArray *obsolete = [NSMutableArray array];
    for (NSString *key in backup) {
        if (!desired[key]) {
            [obsolete addObject:key];
        }
    }
    for (NSString *key in obsolete) {
        id original = backup[key];
        [self setISPValue:original forKey:key];
        [backup removeObjectForKey:key];
        changed = YES;
    }

    for (NSString *key in desired) {
        if (!backup[key]) {
            CFPropertyListRef current = [self copyISPValue:key];
            backup[key] = current ? CFBridgingRelease(current) : [NSNull null];
        }
        id target = desired[key];
        CFPropertyListRef current = [self copyISPValue:key];
        BOOL matches = current && CFEqual(current, (__bridge CFPropertyListRef)target);
        if (current) CFRelease(current);
        if (!matches) {
            [self setISPValue:target forKey:key];
            changed = YES;
        }
    }

    if (changed) {
        [self saveBackup:backup];
        CFPreferencesAppSynchronize((__bridge CFStringRef)[self ispDomain]);
    }
}

@end

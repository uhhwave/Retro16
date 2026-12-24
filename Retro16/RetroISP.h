#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface RetroISP : NSObject

/// Shared preference domain read by H10ISPGetCFPreferenceNumber in iOS 15.1.
+ (NSString *)ispDomain;

/// Read tweak preferences from the mobile user's plist regardless of the calling process uid.
+ (NSDictionary<NSString *, id> *)tweakPreferences;
+ (BOOL)boolForKey:(NSString *)key fallback:(BOOL)fallback;
+ (double)doubleForKey:(NSString *)key fallback:(double)fallback;

/// Apply or revert the 2016 ISP preference set in com.apple.coremedia.
/// Must be called from a root process (applecamerad) to affect the ISP.
+ (void)syncFromPreferences;

@end

NS_ASSUME_NONNULL_END

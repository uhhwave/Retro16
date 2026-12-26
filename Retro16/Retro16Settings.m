/* Retro16Settings — PSListController subclass for PreferenceLoader. */
typedef struct objc_object *id;
typedef struct objc_class *Class;
typedef void *SEL;

extern Class objc_getClass(const char *);
extern SEL sel_registerName(const char *);

@interface NSObject
+ (id)bundleWithIdentifier:(id)identifier;
- (id)description;
@end

@interface PSListController : NSObject
- (id)loadSpecifiersFromPlistName:(id)name target:(id)target bundle:(id)bundle;
- (id)loadSpecifiersFromPlistName:(id)name target:(id)target;
@end

@interface Retro16SettingsController : PSListController {
@private
    id _specifiers;
}
- (id)specifiers;
@end

@implementation Retro16SettingsController
- (id)specifiers {
    if (!_specifiers) {
        id bundle = [objc_getClass("NSBundle") bundleWithIdentifier:@"com.wave.retro16.settings"];
        if (bundle) {
            _specifiers = [self loadSpecifiersFromPlistName:@"Root" target:self bundle:bundle];
        } else {
            _specifiers = [self loadSpecifiersFromPlistName:@"Root" target:self];
        }
    }
    return _specifiers;
}
@end

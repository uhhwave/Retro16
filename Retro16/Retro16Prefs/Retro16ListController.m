#import <Preferences/PSListController.h>

@interface Retro16ListController : PSListController
@end

@implementation Retro16ListController

- (NSArray *)specifiers {
    if (!_specifiers) {
        _specifiers = [self loadSpecifiersFromPlistName:@"Root" target:self];
    }
    return _specifiers;
}

@end

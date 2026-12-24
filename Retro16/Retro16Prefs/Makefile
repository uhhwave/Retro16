TARGET = iphone:clang:15.1:15.1
ARCHS = arm64e
THEOS_PACKAGE_SCHEME = rootless

include $(THEOS)/makefiles/common.mk

BUNDLE_NAME = Retro16

Retro16_FILES = Retro16ListController.m
Retro16_INSTALL_PATH = /Library/PreferenceBundles
Retro16_FRAMEWORKS = UIKit Preferences
Retro16_CFLAGS = -fobjc-arc

include $(THEOS_MAKE_PATH)/bundle.mk

TARGET = iphone:clang:15.1:15.1
ARCHS = arm64e
THEOS_PACKAGE_SCHEME = rootless
INSTALL_TARGET_PROCESSES = Camera

include $(THEOS)/makefiles/common.mk

TWEAK_NAME = Retro16
Retro16_FILES = Tweak.xm RetroGrade.m RetroISP.m
Retro16_FRAMEWORKS = Foundation CoreGraphics CoreImage ImageIO
Retro16_CFLAGS = -fobjc-arc

include $(THEOS_MAKE_PATH)/tweak.mk

SUBPROJECTS += Retro16Prefs
include $(THEOS_MAKE_PATH)/aggregate.mk

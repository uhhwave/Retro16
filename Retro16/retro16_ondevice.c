/* Retro16 on-device build (pure C + ObjC runtime + CoreFoundation/ImageIO).
 * Compiled with device clang-16 and loaded by ElleKit; no Theos SDK needed.
 * Mirrors RetroGrade.m + RetroISP.m + Tweak.xm behavior.
 */
typedef const void *CFTypeRef;
typedef CFTypeRef CFStringRef;
typedef CFTypeRef CFDataRef;
typedef CFTypeRef CFMutableDataRef;
typedef CFTypeRef CFDictionaryRef;
typedef CFTypeRef CFMutableDictionaryRef;
typedef CFTypeRef CFNumberRef;
typedef CFTypeRef CFPropertyListRef;
typedef CFTypeRef CGImageSourceRef;
typedef CFTypeRef CGImageDestinationRef;
typedef CFTypeRef CGColorSpaceRef;
typedef CFTypeRef CGContextRef;
typedef CFTypeRef CGImageRef;
typedef unsigned long size_t;
typedef unsigned char UInt8;
typedef struct objc_object *id;
typedef int CVReturn;
typedef struct __sFILE FILE;
typedef long NSInteger;
typedef int BOOL;
#define NULL ((void *)0)
static void retro_uncaught_exception(id ex);

#define SEEK_SET 0
#define SEEK_END 2
extern FILE *fopen(const char *, const char *);
extern int fseek(FILE *, long, int);
extern long ftell(FILE *);
extern int fclose(FILE *);
extern size_t fread(void *, size_t, size_t, FILE *);
extern size_t fwrite(const void *, size_t, size_t, FILE *);
extern int remove(const char *);
extern int rename(const char *, const char *);
extern char *getenv(const char *);
extern int usleep(unsigned int);
extern void *malloc(size_t);
extern void free(void *);

typedef struct { double x, y; } CGPoint;
typedef struct { double width, height; } CGSize;
typedef struct { CGPoint origin; CGSize size; } CGRect;
typedef struct { double r, g, b, a; } CIColor;

struct objc_class;
struct objc_method;
typedef struct objc_class *Class;
typedef struct objc_method *Method;
typedef void *IMP;
typedef const char *SEL;

extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);
extern long write(int, const void *, unsigned long);
extern int snprintf(char *, unsigned long, const char *, ...);
extern const char *getprogname(void);
extern int strcmp(const char *, const char *);
static Class (*objc_getClassFn)(const char *);
static SEL (*sel_registerNameFn)(const char *);
static Method (*class_getInstanceMethodFn)(Class, SEL);
static IMP (*method_getImplementationFn)(Method);
static IMP (*method_setImplementationFn)(Method, IMP);
static id (*objc_msgSendFn)(id, SEL, ...);
static Class (*object_getClassFn)(id);
static const char *(*class_getNameFn)(Class);
/* arm64 passes variadic args on the stack but objc_msgSend expects registers:
 * dispatch to exact non-variadic prototypes instead of a variadic cast. */
#define OBJC_MSG0(t, s) \
    ((id (*)(id, SEL))objc_msgSendFn)((id)(t), sel_registerName(s))
#define OBJC_MSG1(t, s, a) \
    ((id (*)(id, SEL, id))objc_msgSendFn)((id)(t), sel_registerName(s), (id)(a))
#define OBJC_MSG2(t, s, a, b) \
    ((id (*)(id, SEL, id, id))objc_msgSendFn)((id)(t), sel_registerName(s), (id)(a), (id)(b))
#define OBJC_MSG3(t, s, a, b, c) \
    ((id (*)(id, SEL, id, id, id))objc_msgSendFn)((id)(t), sel_registerName(s), (id)(a), (id)(b), (id)(c))
#define OBJC_MSG4(t, s, a, b, c, d) \
    ((id (*)(id, SEL, id, id, id, id))objc_msgSendFn)((id)(t), sel_registerName(s), (id)(a), (id)(b), (id)(c), (id)(d))
#define _OBJC_PICK(_1,_2,_3,_4,_5,_6,NAME,...) NAME
#define OBJC_MSG(...) _OBJC_PICK(__VA_ARGS__, OBJC_MSG4, OBJC_MSG3, OBJC_MSG2, OBJC_MSG1, OBJC_MSG0)(__VA_ARGS__)
#define objc_getClass objc_getClassFn
#define sel_registerName sel_registerNameFn
#define class_getInstanceMethod class_getInstanceMethodFn
#define method_getImplementation method_getImplementationFn
#define method_setImplementation method_setImplementationFn

#define RTLD_NOW 2
#define kCFStringEncodingUTF8 0x08000100
#define kCFNumberSInt32Type 3
#define kCFNumberDoubleType 13
#define kCGBitmapByteOrder32Little (1u << 20)
#define kCGImageAlphaNoneSkipFirst 6
#define kCGImageAlphaPremultipliedLast 1

static void *libCF, *libCG, *libIO, *libObjC, *libCM, *libCV;

/* CoreFoundation */
static CFStringRef (*CFStr)(void *, const char *, unsigned int);
static CFTypeRef (*CFAutorelease)(CFTypeRef);
static CFPropertyListRef (*CFCopyAppVal)(CFStringRef, CFStringRef);
static CFPropertyListRef (*CFCopyVal)(CFStringRef, CFStringRef, CFStringRef, CFStringRef);
static void (*CFSetAppVal)(CFStringRef, CFPropertyListRef, CFStringRef);
static void (*CFSetVal)(CFStringRef, CFPropertyListRef, CFStringRef, CFStringRef, CFStringRef);
static int (*CFAppSync)(CFStringRef);
static CFNumberRef (*CFNumCreate)(void *, int, const void *);
static int (*CFNumGetDouble)(CFNumberRef, int, double *);
static int (*CFNumGetInt)(CFNumberRef, int, int *);
static unsigned long (*CFGetTypeID)(CFTypeRef);
static unsigned long (*CFNumTypeID)(void);
static unsigned long (*CFBoolTypeID)(void);
static int (*CFBoolGetValue)(CFTypeRef);
static unsigned long (*CFDictTypeID)(void);
static int (*CFEq)(CFTypeRef, CFTypeRef);
static CFTypeRef (*CFRet)(CFTypeRef);
static void (*CFRel)(CFTypeRef);
static CFPropertyListRef (*CFPLCreateData)(void *, CFDataRef, unsigned int, unsigned int *, void **);
static CFMutableDataRef (*CFDataCreateMutable)(void *, unsigned long);
static const UInt8 *(*CFDataGetBytesPtr)(CFDataRef);
static unsigned long (*CFDataGetLength)(CFDataRef);
static void (*CFDataAppendBytes)(CFMutableDataRef, const UInt8 *, unsigned long);
static CFDictionaryRef (*CFDictCreate)(void *, const void **, const void **, unsigned long, void *);
static CFMutableDictionaryRef (*CFDictCreateMutableCopy)(void *, unsigned long, CFDictionaryRef);
static void (*CFDictSetValue)(CFMutableDictionaryRef, const void *, const void *);
static CFTypeRef (*CFDictGetValue)(CFDictionaryRef, CFStringRef);
static CFDataRef (*CFDataCreate)(void *, const UInt8 *, unsigned long);
static CFStringRef kCurUser, kAnyHost;

/* ImageIO / CoreGraphics */
static CGImageSourceRef (*CGSrcCreateData)(CFDataRef, CFDictionaryRef);
static CGImageRef (*CGSrcCreateImage)(CGImageSourceRef, unsigned long, CFDictionaryRef);
static CFStringRef (*CGSrcGetType)(CGImageSourceRef);
static CFDictionaryRef (*CGSrcCopyProps)(CGImageSourceRef, unsigned long, CFDictionaryRef);
static unsigned long (*CGImageGetWidth)(CGImageRef);
static unsigned long (*CGImageGetHeight)(CGImageRef);
static CGColorSpaceRef (*CGColorSpaceDeviceRGB)(void);
static CGContextRef (*CGBitmapCtxCreate)(void *, unsigned long, unsigned long, unsigned long,
                                         unsigned long, CGColorSpaceRef, unsigned int);
static UInt8 *(*CGBitmapCtxGetData)(CGContextRef);
static CGImageRef (*CGBitmapCtxCreateImage)(CGContextRef);
static void (*CGContextDrawImage)(CGContextRef, CGRect, CGImageRef);
static void (*CGContextRelease)(CGContextRef);
static void (*CGColorSpaceRelease)(CGColorSpaceRef);
static void (*CGImageRelease)(CGImageRef);
static void (*CGRelease)(CFTypeRef);
static CGImageDestinationRef (*CGDestCreateData)(CFMutableDataRef, CFStringRef, unsigned long, CFDictionaryRef);
static int (*CGDestAddImage)(CGImageDestinationRef, CGImageRef, CFDictionaryRef);
static int (*CGDestFinalize)(CGImageDestinationRef);

/* CoreMedia / CoreVideo */
static void *(*CMSampleBufferGetImageBuffer)(void *);
static void *(*CMSampleBufferGetFormatDescription)(void *);
static int (*CMSampleBufferGetSampleTimingInfo)(void *, unsigned long, void *);
static int (*CMSampleBufferCreateReadyWithImageBuffer)(void *, void *, void *, const void *, void **);
static int (*CMVideoFormatDescriptionCreateForImageBuffer)(void *, void *, void **);
static int (*CVPixelBufferCreate)(void *, unsigned long, unsigned long, unsigned int, void *, void **);
static int (*CVPixelBufferPoolCreatePixelBuffer)(void *, void *, void **);
static int (*CVPixelBufferPoolCreate)(void *, void *, void *, void **);
static int (*CVPixelBufferLockBaseAddress)(void *, unsigned long);
static int (*CVPixelBufferUnlockBaseAddress)(void *, unsigned long);
static void *(*CVPixelBufferGetBaseAddress)(void *);
static void *(*CVPixelBufferGetBaseAddressOfPlane)(void *, unsigned long);
static unsigned long (*CVPixelBufferGetWidth)(void *);
static unsigned long (*CVPixelBufferGetHeight)(void *);
static unsigned long (*CVPixelBufferGetBytesPerRow)(void *);
static unsigned long (*CVPixelBufferGetBytesPerRowOfPlane)(void *, unsigned long);
static unsigned int (*CVPixelBufferGetPixelFormatType)(void *);

static void logline(const char *s) {
    unsigned long n = 0;
    while (s[n]) n++;
    write(2, "[Retro16] ", 10);
    write(2, s, n);
    write(2, "\n", 1);
    FILE *f = fopen("/tmp/retro16.log", "a");
    if (f) { fwrite("[Retro16] ", 1, 10, f); fwrite(s, 1, n, f); fwrite("\n", 1, 1, f); fclose(f); }
}

static int load_syms(void) {
    libCF = dlopen("/System/Library/Frameworks/CoreFoundation.framework/CoreFoundation", RTLD_NOW);
    libCG = dlopen("/System/Library/Frameworks/CoreGraphics.framework/CoreGraphics", RTLD_NOW);
    libIO = dlopen("/System/Library/Frameworks/ImageIO.framework/ImageIO", RTLD_NOW);
    libObjC = dlopen("/usr/lib/libobjc.A.dylib", RTLD_NOW);
    libCM = dlopen("/System/Library/Frameworks/CoreMedia.framework/CoreMedia", RTLD_NOW);
    libCV = dlopen("/System/Library/Frameworks/CoreVideo.framework/CoreVideo", RTLD_NOW);
    dlopen("/System/Library/Frameworks/AVFoundation.framework/AVFoundation", RTLD_NOW);
    if (!libCF || !libCG || !libIO || !libObjC) return 0;
    objc_getClassFn = dlsym(libObjC, "objc_getClass");
    sel_registerNameFn = dlsym(libObjC, "sel_registerName");
    class_getInstanceMethodFn = dlsym(libObjC, "class_getInstanceMethod");
    method_getImplementationFn = dlsym(libObjC, "method_getImplementation");
    method_setImplementationFn = dlsym(libObjC, "method_setImplementation");
    objc_msgSendFn = dlsym(libObjC, "objc_msgSend");
    object_getClassFn = dlsym(libObjC, "object_getClass");
    class_getNameFn = dlsym(libObjC, "class_getName");

    CFStr = dlsym(libCF, "CFStringCreateWithCString");
    CFAutorelease = dlsym(libCF, "CFAutorelease");
    CFCopyAppVal = dlsym(libCF, "CFPreferencesCopyAppValue");
    CFCopyVal = dlsym(libCF, "CFPreferencesCopyValue");
    CFSetAppVal = dlsym(libCF, "CFPreferencesSetAppValue");
    CFSetVal = dlsym(libCF, "CFPreferencesSetValue");
    CFAppSync = dlsym(libCF, "CFPreferencesAppSynchronize");
    CFNumCreate = dlsym(libCF, "CFNumberCreate");
    CFNumGetDouble = dlsym(libCF, "CFNumberGetValue");
    CFNumGetInt = dlsym(libCF, "CFNumberGetValue");
    CFGetTypeID = dlsym(libCF, "CFGetTypeID");
    CFNumTypeID = dlsym(libCF, "CFNumberGetTypeID");
    CFBoolTypeID = dlsym(libCF, "CFBooleanGetTypeID");
    CFBoolGetValue = dlsym(libCF, "CFBooleanGetValue");
    CFDictTypeID = dlsym(libCF, "CFDictionaryGetTypeID");
    CFEq = dlsym(libCF, "CFEqual");
    CFRet = dlsym(libCF, "CFRetain");
    CFRel = dlsym(libCF, "CFRelease");
    CFPLCreateData = dlsym(libCF, "CFPropertyListCreateWithData");
    CFDataCreateMutable = dlsym(libCF, "CFDataCreateMutable");
    CFDataGetBytesPtr = dlsym(libCF, "CFDataGetBytePtr");
    CFDataGetLength = dlsym(libCF, "CFDataGetLength");
    CFDataAppendBytes = dlsym(libCF, "CFDataAppendBytes");
    CFDictCreate = dlsym(libCF, "CFDictionaryCreate");
    CFDictCreateMutableCopy = dlsym(libCF, "CFDictionaryCreateMutableCopy");
    CFDictSetValue = dlsym(libCF, "CFDictionarySetValue");
    CFDictGetValue = dlsym(libCF, "CFDictionaryGetValue");
    CFDataCreate = dlsym(libCF, "CFDataCreate");
    kCurUser = *(CFStringRef *)dlsym(libCF, "kCFPreferencesCurrentUser");
    kAnyHost = *(CFStringRef *)dlsym(libCF, "kCFPreferencesAnyHost");

    CGSrcCreateData = dlsym(libIO, "CGImageSourceCreateWithData");
    CGSrcCreateImage = dlsym(libIO, "CGImageSourceCreateImageAtIndex");
    CGSrcGetType = dlsym(libIO, "CGImageSourceGetType");
    CGSrcCopyProps = dlsym(libIO, "CGImageSourceCopyPropertiesAtIndex");
    CGImageGetWidth = dlsym(libCG, "CGImageGetWidth");
    CGImageGetHeight = dlsym(libCG, "CGImageGetHeight");
    CGColorSpaceDeviceRGB = dlsym(libCG, "CGColorSpaceCreateDeviceRGB");
    CGBitmapCtxCreate = dlsym(libCG, "CGBitmapContextCreate");
    CGBitmapCtxGetData = dlsym(libCG, "CGBitmapContextGetData");
    CGBitmapCtxCreateImage = dlsym(libCG, "CGBitmapContextCreateImage");
    CGContextDrawImage = dlsym(libCG, "CGContextDrawImage");
    CGContextRelease = dlsym(libCG, "CGContextRelease");
    CGColorSpaceRelease = dlsym(libCG, "CGColorSpaceRelease");
    CGImageRelease = dlsym(libCG, "CGImageRelease");
    CGRelease = dlsym(libCG, "CGImageRelease");
    CGDestCreateData = dlsym(libIO, "CGImageDestinationCreateWithData");
    CGDestAddImage = dlsym(libIO, "CGImageDestinationAddImage");
    CGDestFinalize = dlsym(libIO, "CGImageDestinationFinalize");
    if (libCM && libCV) {
        CMSampleBufferGetImageBuffer = dlsym(libCM, "CMSampleBufferGetImageBuffer");
        CMSampleBufferGetFormatDescription = dlsym(libCM, "CMSampleBufferGetFormatDescription");
        CMSampleBufferGetSampleTimingInfo = dlsym(libCM, "CMSampleBufferGetSampleTimingInfo");
        CMSampleBufferCreateReadyWithImageBuffer = dlsym(libCM, "CMSampleBufferCreateReadyWithImageBuffer");
        CMVideoFormatDescriptionCreateForImageBuffer = dlsym(libCM, "CMVideoFormatDescriptionCreateForImageBuffer");
        CVPixelBufferCreate = dlsym(libCV, "CVPixelBufferCreate");
        CVPixelBufferPoolCreatePixelBuffer = dlsym(libCV, "CVPixelBufferPoolCreatePixelBuffer");
        CVPixelBufferPoolCreate = dlsym(libCV, "CVPixelBufferPoolCreate");
        CVPixelBufferLockBaseAddress = dlsym(libCV, "CVPixelBufferLockBaseAddress");
        CVPixelBufferUnlockBaseAddress = dlsym(libCV, "CVPixelBufferUnlockBaseAddress");
        CVPixelBufferGetBaseAddress = dlsym(libCV, "CVPixelBufferGetBaseAddress");
        CVPixelBufferGetBaseAddressOfPlane = dlsym(libCV, "CVPixelBufferGetBaseAddressOfPlane");
        CVPixelBufferGetWidth = dlsym(libCV, "CVPixelBufferGetWidth");
        CVPixelBufferGetHeight = dlsym(libCV, "CVPixelBufferGetHeight");
        CVPixelBufferGetBytesPerRow = dlsym(libCV, "CVPixelBufferGetBytesPerRow");
        CVPixelBufferGetBytesPerRowOfPlane = dlsym(libCV, "CVPixelBufferGetBytesPerRowOfPlane");
        CVPixelBufferGetPixelFormatType = dlsym(libCV, "CVPixelBufferGetPixelFormatType");
    }
    return CFStr && CFCopyAppVal && CFSetVal && CFAppSync && CFNumCreate && CFDataCreateMutable &&
           CFDictGetValue && CFDataCreate && CFRet && CFBoolGetValue &&
           CGSrcCreateData && CGDestCreateData &&
           CGContextDrawImage && kCurUser && kAnyHost &&
           objc_getClassFn && sel_registerNameFn && class_getInstanceMethodFn &&
           method_getImplementationFn && method_setImplementationFn && objc_msgSendFn;
}

/* ---- Preferences ---- */

static CFStringRef cstr(const char *s) {
    return CFStr ? CFStr(0, s, kCFStringEncodingUTF8) : NULL;
}

static CFTypeRef lookup_pref(CFDictionaryRef dict, CFStringRef k) {
    if (dict) {
        CFTypeRef v = CFDictGetValue(dict, k);
        if (v && CFRet) return CFRet(v);
    }
    /* Sandboxed Camera cannot fopen /var/mobile/Library/Preferences; cfprefsd can. */
    CFStringRef dom = cstr("com.wave.retro16");
    CFTypeRef v = (dom && CFCopyAppVal) ? CFCopyAppVal(k, dom) : NULL;
    if (dom) CFRel(dom);
    return v;
}

static int pref_bool(CFDictionaryRef dict, const char *key, int fallback) {
    CFStringRef k = cstr(key);
    if (!k || !CFDictGetValue) return fallback;
    CFTypeRef v = lookup_pref(dict, k);
    CFRel(k);
    if (!v) return fallback;
    int result = fallback;
    unsigned long t = CFGetTypeID(v);
    if (t == CFNumTypeID()) {
        int i = 0;
        CFNumGetInt((CFNumberRef)v, kCFNumberSInt32Type, &i);
        result = i;
    } else if (t == CFBoolTypeID() && CFBoolGetValue) {
        result = CFBoolGetValue(v);
    }
    CFRel(v);
    return result;
}

static double pref_double(CFDictionaryRef dict, const char *key, double fallback) {
    CFStringRef k = cstr(key);
    if (!k || !CFDictGetValue || !CFNumTypeID) return fallback;
    CFTypeRef v = lookup_pref(dict, k);
    CFRel(k);
    if (!v || CFGetTypeID(v) != CFNumTypeID()) {
        if (v) CFRel(v);
        return fallback;
    }
    double d = 0;
    CFNumGetDouble((CFNumberRef)v, kCFNumberDoubleType, &d);
    CFRel(v);
    return d;
}

#define PREFS_MOBILE "/var/mobile/Library/Preferences/com.wave.retro16.plist"
#define PREFS_JB "/var/jb/Library/Preferences/com.wave.retro16.plist"

static CFDictionaryRef prefs_from_path(const char *path) {
    FILE *fp = fopen(path, "rb");
    if (!fp) return NULL;
    fseek(fp, 0, SEEK_END);
    long len = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    if (len <= 0 || len > 65536) { fclose(fp); return NULL; }
    UInt8 *buf = malloc((unsigned long)len);
    if (!buf) { fclose(fp); return NULL; }
    if (fread(buf, 1, (unsigned long)len, fp) != (unsigned long)len) { free(buf); fclose(fp); return NULL; }
    fclose(fp);
    CFDataRef d = CFDataCreate(0, buf, (unsigned long)len);
    free(buf);
    if (!d) return NULL;
    CFDictionaryRef out = (CFDictionaryRef)CFPLCreateData(0, d, 0, NULL, NULL);
    CFRel(d);
    return (out && CFGetTypeID(out) == CFDictTypeID()) ? out : NULL;
}

static CFDictionaryRef load_tweak_prefs(void) {
    CFDictionaryRef p = prefs_from_path(PREFS_MOBILE);
    if (p) return p;
    return prefs_from_path(PREFS_JB);
}

static const char *const kISPKeys[] = {
    "DefaultFusionMode", "Cam0HRLTM", "EnableLTMLuts",
    "EnableLTMStaticCLUT", "EnableLocalHist"
};
#define ISP_KEY_COUNT 5

#define COREMEDIA_PATH "/var/mobile/Library/Preferences/com.apple.coremedia.plist"
#define BACKUP_PATH "/var/mobile/Library/Preferences/com.wave.retro16.ispbackup.plist"

static CFDictionaryRef load_plist_file(const char *path) {
    FILE *fp = fopen(path, "rb");
    if (!fp) return NULL;
    fseek(fp, 0, SEEK_END);
    long len = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    if (len <= 0 || len > 1048576) { fclose(fp); return NULL; }
    UInt8 *buf = malloc((unsigned long)len);
    if (!buf) { fclose(fp); return NULL; }
    size_t got = fread(buf, 1, (unsigned long)len, fp);
    fclose(fp);
    if (got != (unsigned long)len) { free(buf); return NULL; }
    CFDataRef d = CFDataCreate(0, buf, (unsigned long)len);
    free(buf);
    if (!d) return NULL;
    CFPropertyListRef pl = CFPLCreateData(0, d, 0, NULL, NULL);
    CFRel(d);
    return (pl && CFGetTypeID(pl) == CFDictTypeID()) ? (CFDictionaryRef)pl : NULL;
}

static int copy_file(const char *src, const char *dst) {
    FILE *in = fopen(src, "rb");
    if (!in) return 0;
    fseek(in, 0, SEEK_END);
    long len = ftell(in);
    fseek(in, 0, SEEK_SET);
    if (len < 0 || len > 1048576) { fclose(in); return 0; }
    UInt8 *buf = malloc((unsigned long)len);
    if (!buf) { fclose(in); return 0; }
    size_t got = len ? fread(buf, 1, (unsigned long)len, in) : 0;
    fclose(in);
    if (got != (unsigned long)len) { free(buf); return 0; }
    FILE *out = fopen(dst, "wb");
    if (!out) { free(buf); return 0; }
    int ok = (!len || fwrite(buf, 1, (unsigned long)len, out) == (unsigned long)len);
    fclose(out);
    free(buf);
    return ok;
}

static void sync_isp_prefs(CFDictionaryRef prefs) {
    CFStringRef dom = cstr("com.apple.coremedia");
    int active = pref_bool(prefs, "Enabled", 0) || pref_bool(prefs, "ISPOverrides", 0);
    int applyStrict = pref_bool(prefs, "StrictLTM", 0);

    CFDictionaryRef backup = load_plist_file(BACKUP_PATH);
    if (!active) {
        /* Restore each key's original value from the backup snapshot. */
        for (unsigned int i = 0; i < ISP_KEY_COUNT; i++) {
            CFStringRef key = cstr(kISPKeys[i]);
            CFPropertyListRef orig = backup ? CFDictGetValue(backup, key) : NULL;
            CFSetVal(key, orig, dom, kCurUser, kAnyHost);
            CFRel(key);
        }
        CFAppSync(dom);
        copy_file(BACKUP_PATH, COREMEDIA_PATH);
        if (backup) CFRel(backup);
        remove(BACKUP_PATH);
        CFRel(dom);
        logline("ISP prefs restored");
        return;
    }

    /* Snapshot the original file once, before the first write. */
    FILE *bak = fopen(BACKUP_PATH, "rb");
    if (bak) {
        fclose(bak);
    } else {
        FILE *cur = fopen(COREMEDIA_PATH, "rb");
        if (cur) {
            fclose(cur);
            copy_file(COREMEDIA_PATH, BACKUP_PATH);
        } else {
            /* No pre-existing file: empty backup marks "nothing to restore". */
            FILE *empty = fopen(BACKUP_PATH, "wb");
            if (empty) fclose(empty);
        }
    }

    for (unsigned int i = 0; i < ISP_KEY_COUNT; i++) {
        int shouldSet = (i < 2) || applyStrict;
        if (!shouldSet) continue;
        CFStringRef key = cstr(kISPKeys[i]);
        CFPropertyListRef orig = backup ? CFDictGetValue(backup, key) : NULL;
        if (orig) {
            CFSetVal(key, orig, dom, kCurUser, kAnyHost);
        } else {
            int zero = 0;
            CFNumberRef num = CFNumCreate(0, kCFNumberSInt32Type, &zero);
            CFSetVal(key, num, dom, kCurUser, kAnyHost);
            CFRel(num);
        }
        CFRel(key);
    }
    if (backup) CFRel(backup);
    int synced = CFAppSync(dom);
    CFStringRef k = cstr("DefaultFusionMode");
    CFPropertyListRef check = CFCopyVal(k, dom, kCurUser, kAnyHost);
    CFNumberRef cn = (check && CFGetTypeID(check) == CFNumTypeID()) ? (CFNumberRef)check : NULL;
    int cv = -1;
    if (cn) CFNumGetInt(cn, kCFNumberSInt32Type, &cv);
    char msg[128];
    snprintf(msg, sizeof(msg), "sync=%d DefaultFusionMode=%d", synced, cv);
    logline(msg);
    if (check) CFRel(check);
    if (k) CFRel(k);
    CFRel(dom);
}

/* ---- 2016 grade (pure C over RGBA bitmap) ---- */

static double clamp01(double v) { return v < 0 ? 0 : (v > 1 ? 1 : v); }
static unsigned char clamp255(double v) {
    int i = (int)(v + 0.5);
    return (unsigned char)(i < 0 ? 0 : (i > 255 ? 255 : i));
}

/* Lifted blacks, gentle S-curve, slightly rolled highlights (H9 approximation). */
static double tone(double x, double strength) {
    double black = 0.012 * strength;
    double y = (x + black) / (1.0 + black);
    y = y * y * (3.0 - 2.0 * y) * 0.22 + y * 0.78;
    double roll = 0.025 * strength;
    if (y > 1.0 - roll) y = (1.0 - roll) + (y - (1.0 - roll)) * 0.45;
    return clamp01(y);
}

static void grade_rgba(UInt8 *px, unsigned long width, unsigned long height,
                       double strength, double warmth, double grain) {
    if (strength <= 0.001) return;
    if (strength > 1.5) strength = 1.5;
    if (warmth > 1.5) warmth = 1.5;
    if (grain > 1.5) grain = 1.5;

    double rGain = 1.0 + 0.030 * strength * warmth;
    double gGain = 1.0 + 0.005 * strength * warmth;
    double bGain = 1.0 - 0.040 * strength * warmth;
    double bias = 0.006 * strength;
    double noiseAmp = 0.040 * grain * strength * 255.0;
    unsigned int seed = 0x2016cafeu;

    /* 3-tap soft horizontal/vertical blur to undo A13 micro-sharpening. */
    unsigned long n = width * height;
    UInt8 *src = malloc(n * 4);
    if (!src) return;
    for (unsigned long i = 0; i < n * 4; i++) src[i] = px[i];
    double blurMix = 0.45 * strength;
    if (blurMix > 0.7) blurMix = 0.7;

    for (unsigned long y = 0; y < height; y++) {
        for (unsigned long x = 0; x < width; x++) {
            unsigned long idx = (y * width + x) * 4;
            double sum[3] = {0, 0, 0};
            double wsum = 0;
            for (int dy = -1; dy <= 1; dy++) {
                long yy = (long)y + dy;
                if (yy < 0 || yy >= (long)height) continue;
                for (int dx = -1; dx <= 1; dx++) {
                    long xx = (long)x + dx;
                    if (xx < 0 || xx >= (long)width) continue;
                    double w = (dx == 0 && dy == 0) ? 2.0 : 1.0;
                    unsigned long j = ((unsigned long)yy * width + (unsigned long)xx) * 4;
                    sum[0] += src[j] * w; sum[1] += src[j+1] * w; sum[2] += src[j+2] * w;
                    wsum += w;
                }
            }
            double c[3];
            for (int k = 0; k < 3; k++) {
                double orig = src[idx + k] / 255.0;
                double blurred = sum[k] / wsum / 255.0;
                c[k] = orig * (1.0 - blurMix) + blurred * blurMix;
            }
            c[0] = c[0] * rGain + bias;
            c[1] = c[1] * gGain + bias * 0.66;
            c[2] = c[2] * bGain + bias * 0.33;
            double sat = 1.0 + 0.035 * strength;
            double luma = 0.299 * c[0] + 0.587 * c[1] + 0.114 * c[2];
            for (int k = 0; k < 3; k++) {
                c[k] = tone(clamp01(luma + (c[k] - luma) * sat), strength);
            }
            seed = seed * 1664525u + 1013904223u;
            double noise = ((double)(seed >> 16) / 65535.0 - 0.5) * noiseAmp;
            for (int k = 0; k < 3; k++) px[idx + k] = clamp255((c[k] * 255.0) + noise);
            px[idx + 3] = src[idx + 3];
        }
    }
    free(src);
}

static void set_str(CFMutableDictionaryRef d, const char *key, const char *val) {
    if (!d || !CFDictSetValue) return;
    CFStringRef k = cstr(key), v = cstr(val);
    if (k && v) CFDictSetValue(d, k, v);
    if (k) CFRel(k);
    if (v) CFRel(v);
}

static CFDictionaryRef spoof_still_metadata(CFDictionaryRef props) {
    if (!props || !CFDictCreateMutableCopy || !CFDictSetValue) return props;
    CFMutableDictionaryRef out = CFDictCreateMutableCopy(0, 0, props);
    if (!out) return props;
    CFStringRef tiffKey = cstr("TIFF"), exifKey = cstr("Exif");
    if (tiffKey) {
        CFDictionaryRef tiff = (CFDictionaryRef)CFDictGetValue(out, tiffKey);
        CFMutableDictionaryRef mt = tiff ? CFDictCreateMutableCopy(0, 0, tiff) : NULL;
        if (mt) {
            set_str(mt, "Model", "iPhone 8");
            set_str(mt, "HostComputer", "iPhone 8");
            CFDictSetValue(out, tiffKey, mt);
            CFRel(mt);
        }
        CFRel(tiffKey);
    }
    if (exifKey) {
        CFDictionaryRef exif = (CFDictionaryRef)CFDictGetValue(out, exifKey);
        CFMutableDictionaryRef me = exif ? CFDictCreateMutableCopy(0, 0, exif) : NULL;
        if (me) {
            set_str(me, "LensMake", "Apple");
            set_str(me, "LensModel", "iPhone 8 back camera 4.15mm f/1.8");
            CFDictSetValue(out, exifKey, me);
            CFRel(me);
        }
        CFRel(exifKey);
    }
    return out;
}

static CFDataRef grade_jpeg_data(CFDataRef input, CFDictionaryRef prefs) {
    if (!input || CFDataGetLength(input) < 64) return NULL;
    CGImageSourceRef src = CGSrcCreateData(input, NULL);
    if (!src) return NULL;
    CFStringRef uti = CGSrcGetType ? CGSrcGetType(src) : NULL;
    CFDictionaryRef props = CGSrcCopyProps ? CGSrcCopyProps(src, 0, NULL) : NULL;
    CGImageRef img = CGSrcCreateImage(src, 0, NULL);
    CGRelease(src);
    if (!img) {
        if (uti) CFRel(uti);
        if (props) CFRel(props);
        return NULL;
    }

    unsigned long w = CGImageGetWidth(img), h = CGImageGetHeight(img);
    CGColorSpaceRef cs = CGColorSpaceDeviceRGB();
    unsigned int bmi = kCGBitmapByteOrder32Little | kCGImageAlphaNoneSkipFirst;
    CGContextRef ctx = CGBitmapCtxCreate(NULL, w, h, 8, w * 4, cs, bmi);
    CGColorSpaceRelease(cs);
    if (!ctx) {
        CGImageRelease(img);
        if (uti) CFRel(uti);
        if (props) CFRel(props);
        return NULL;
    }
    CGRect rect = {{0, 0}, {(double)w, (double)h}};
    CGContextDrawImage(ctx, rect, img);
    CGImageRelease(img);

    UInt8 *px = CGBitmapCtxGetData(ctx);
    if (px) {
        double strength = pref_double(prefs, "LookStrength", 75.0) / 100.0;
        double warmth = pref_double(prefs, "Warmth", 60.0) / 100.0;
        double grain = pref_double(prefs, "Grain", 45.0) / 100.0;
        grade_rgba(px, w, h, strength, warmth, grain);
    }
    CGImageRef graded = CGBitmapCtxCreateImage(ctx);
    CGContextRelease(ctx);
    if (!graded) return NULL;

    CFMutableDataRef out = CFDataCreateMutable(0, 0);
    CFStringRef type = uti ? uti : cstr("public.jpeg");
    CGImageDestinationRef dest = CGDestCreateData(out, type, 1, NULL);
    CFDictionaryRef finalProps = (pref_bool(prefs, "SpoofiPhone8", 1))
        ? spoof_still_metadata(props) : props;
    int ok = dest && CGDestAddImage(dest, graded, finalProps) && CGDestFinalize(dest);
    if (!ok && finalProps != props && dest && props) {
        CGRelease(dest);
        dest = CGDestCreateData(out, type, 1, NULL);
        ok = dest && CGDestAddImage(dest, graded, props) && CGDestFinalize(dest);
    }
    if (dest) CGRelease(dest);
    if (!uti && type) CFRel(type);
    if (finalProps != props && finalProps) CFRel(finalProps);
    if (props) CFRel(props);
    CGImageRelease(graded);
    if (!ok) { CFRel(out); return NULL; }
    return out;
}

/* ---- Video frame grading (YUV420 + BGRA) ---- */

#define FMT_420V 0x34323076u
#define FMT_420F 0x34323066u
#define FMT_BGRA 0x42475241u

/* Grade one CMSampleBuffer into a freshly allocated writable CVPixelBuffer.
   AVAssetReader's IOSurface buffers are read-only, so in-place writes are lost.
   Returns a new sample buffer (caller releases), or the original on failure. */
static void *grade_sample_buffer(void *sbuf, CFDictionaryRef prefs, unsigned long *frameCount) {
#define GRADE_FAIL(tag) do { static int logged_##tag = 0; if (!logged_##tag) { logged_##tag = 1; logline("movie grade fail " #tag); } } while (0)
    if (!sbuf || !CMSampleBufferGetImageBuffer || !CVPixelBufferCreate ||
        !CMSampleBufferCreateReadyWithImageBuffer || !CMSampleBufferGetSampleTimingInfo) { GRADE_FAIL(symbols); return sbuf; }
    void *srcPB = CMSampleBufferGetImageBuffer(sbuf);
    if (!srcPB || !CVPixelBufferLockBaseAddress || !CVPixelBufferGetBaseAddressOfPlane) { GRADE_FAIL(srcPB); return sbuf; }
    unsigned int fmt = CVPixelBufferGetPixelFormatType ? CVPixelBufferGetPixelFormatType(srcPB) : 0;
    if (fmt != FMT_420V && fmt != FMT_420F && fmt != FMT_BGRA) { GRADE_FAIL(fmt); return sbuf; }

    double strength = pref_double(prefs, "LookStrength", 75.0) / 100.0;
    double warmth = pref_double(prefs, "Warmth", 60.0) / 100.0;
    double grain = pref_double(prefs, "Grain", 45.0) / 100.0;
    if (strength <= 0.001) { GRADE_FAIL(strength); return sbuf; }
    if (strength > 1.5) strength = 1.5;
    if (warmth > 1.5) warmth = 1.5;
    if (grain > 1.5) grain = 1.5;

    unsigned long w = CVPixelBufferGetWidth(srcPB);
    unsigned long h = CVPixelBufferGetHeight(srcPB);
    if (!w || !h) { GRADE_FAIL(size); return sbuf; }
    void *dstPB = NULL;
    int createRet = CVPixelBufferCreate(NULL, w, h, fmt, NULL, &dstPB);
    if (createRet != 0 || !dstPB) {
        char m[120];
        snprintf(m, sizeof(m), "movie grade fail create ret=%d", createRet);
        static int loggedCreate = 0;
        if (!loggedCreate) { loggedCreate = 1; logline(m); }
        return sbuf;
    }

    int lockSrc = CVPixelBufferLockBaseAddress(srcPB, 1);
    int lockDst = CVPixelBufferLockBaseAddress(dstPB, 0);
    if (lockSrc != 0 || lockDst != 0) {
        char m[120];
        snprintf(m, sizeof(m), "movie grade fail lock src=%d dst=%d", lockSrc, lockDst);
        static int loggedLock = 0;
        if (!loggedLock) { loggedLock = 1; logline(m); }
        CVPixelBufferUnlockBaseAddress(srcPB, 1);
        CVPixelBufferUnlockBaseAddress(dstPB, 0);
        CFRel(dstPB);
        return sbuf;
    }

    int videoRange = (fmt == FMT_420V);
    double lo = videoRange ? 16.0 : 0.0;
    double hi = videoRange ? 235.0 : 255.0;
    UInt8 yLut[256], cbLut[256], crLut[256];
    for (int i = 0; i < 256; i++) {
        double x = (double)(i - lo) / (hi - lo);
        if (x < 0) x = 0; else if (x > 1) x = 1;
        yLut[i] = clamp255(lo + tone(x, strength) * (hi - lo));
    }
    double sat = 1.0 + 0.035 * strength;
    double cbGain = sat * (1.0 - 0.040 * strength * warmth);
    double crGain = sat * (1.0 + 0.030 * strength * warmth);
    for (int i = 0; i < 256; i++) {
        cbLut[i] = clamp255(128.0 + (i - 128.0) * cbGain);
        crLut[i] = clamp255(128.0 + (i - 128.0) * crGain);
    }
    double noiseAmp = 0.040 * grain * strength * (hi - lo);
    unsigned int seed = 0x2016cafeu + (unsigned int)((*frameCount) * 2654435761u);

    UInt8 *sY = (UInt8 *)CVPixelBufferGetBaseAddressOfPlane(srcPB, 0);
    UInt8 *dY = (UInt8 *)CVPixelBufferGetBaseAddressOfPlane(dstPB, 0);
    unsigned long sYStride = CVPixelBufferGetBytesPerRowOfPlane(srcPB, 0);
    unsigned long dYStride = CVPixelBufferGetBytesPerRowOfPlane(dstPB, 0);
    if (sY && dY) {
        for (unsigned long y = 0; y < h; y++) {
            UInt8 *sr = sY + y * sYStride;
            UInt8 *dr = dY + y * dYStride;
            for (unsigned long x = 0; x < w; x++) {
                seed = seed * 1664525u + 1013904223u;
                double n = ((double)(seed >> 16) / 65535.0 - 0.5) * noiseAmp;
                int v = (int)yLut[sr[x]] + (int)(n + (n >= 0 ? 0.5 : -0.5));
                dr[x] = (UInt8)(v < 0 ? 0 : (v > 255 ? 255 : v));
            }
        }
    }
    unsigned long cHeight = h / 2, cWidth = w / 2;
    for (unsigned long p = 1; p <= 2; p++) {
        UInt8 *sp = (UInt8 *)CVPixelBufferGetBaseAddressOfPlane(srcPB, p);
        UInt8 *dp = (UInt8 *)CVPixelBufferGetBaseAddressOfPlane(dstPB, p);
        if (!sp || !dp) continue;
        unsigned long ss = CVPixelBufferGetBytesPerRowOfPlane(srcPB, p);
        unsigned long ds = CVPixelBufferGetBytesPerRowOfPlane(dstPB, p);
        UInt8 *lut = (p == 1) ? cbLut : crLut;
        for (unsigned long y = 0; y < cHeight; y++) {
            UInt8 *sr = sp + y * ss;
            UInt8 *dr = dp + y * ds;
            for (unsigned long x = 0; x < cWidth; x++) dr[x] = lut[sr[x]];
        }
    }
    CVPixelBufferUnlockBaseAddress(srcPB, 1);
    CVPixelBufferUnlockBaseAddress(dstPB, 0);

    void *fmtDesc = NULL;
    int fdRet = CMVideoFormatDescriptionCreateForImageBuffer
        ? CMVideoFormatDescriptionCreateForImageBuffer(NULL, dstPB, &fmtDesc) : -99;
    unsigned char timing[72];
    int timingRet = (fdRet == 0 && fmtDesc) ? CMSampleBufferGetSampleTimingInfo(sbuf, 0, timing) : -99;
    if (fdRet != 0 || !fmtDesc || timingRet != 0) {
        char m[120];
        snprintf(m, sizeof(m), "movie grade fail timing fdRet=%d ret=%d", fdRet, timingRet);
        GRADE_FAIL(timing);
        logline(m);
        CFRel(dstPB);
        return sbuf;
    }
    void *outSbuf = NULL;
    int createBufRet = CMSampleBufferCreateReadyWithImageBuffer(NULL, dstPB, fmtDesc, timing, &outSbuf);
    if (createBufRet != 0 || !outSbuf) {
        char m[120];
        snprintf(m, sizeof(m), "movie grade fail outSbuf ret=%d", createBufRet);
        static int failLogged = 0;
        if (!failLogged) { failLogged = 1; logline(m); }
        CFRel(dstPB);
        return sbuf;
    }
    if (fmtDesc) CFRel(fmtDesc);
    CFRel(dstPB);
    (*frameCount)++;
    return outSbuf;
}

/* Copy+grade srcPB into a pool pixel buffer from AVAssetWriterInputPixelBufferAdaptor.
   Returns NULL on failure; caller releases the returned pixel buffer. */
static void *grade_pb_into_pool(void *srcPB, void *pool, CFDictionaryRef prefs, unsigned long *frameCount) {
    if (!srcPB || !pool || !CVPixelBufferPoolCreatePixelBuffer ||
        !CVPixelBufferLockBaseAddress || !CVPixelBufferGetBaseAddressOfPlane) return NULL;
    unsigned int fmt = CVPixelBufferGetPixelFormatType ? CVPixelBufferGetPixelFormatType(srcPB) : 0;
    if (fmt != FMT_420V && fmt != FMT_420F) return NULL;
    double strength = pref_double(prefs, "LookStrength", 75.0) / 100.0;
    double warmth = pref_double(prefs, "Warmth", 60.0) / 100.0;
    double grain = pref_double(prefs, "Grain", 45.0) / 100.0;
    if (strength <= 0.001) return NULL;
    if (strength > 1.5) strength = 1.5;
    if (warmth > 1.5) warmth = 1.5;
    if (grain > 1.5) grain = 1.5;
    unsigned long w = CVPixelBufferGetWidth(srcPB), h = CVPixelBufferGetHeight(srcPB);
    if (!w || !h) return NULL;
    void *dstPB = NULL;
    int cr = CVPixelBufferPoolCreatePixelBuffer(NULL, pool, &dstPB);
    if (cr != 0 || !dstPB) {
        static int loggedPool = 0;
        if (!loggedPool) { loggedPool = 1; char m[100]; snprintf(m, sizeof(m), "movie pool ret=%d", cr); logline(m); }
        return NULL;
    }
    if (CVPixelBufferLockBaseAddress(srcPB, 1) != 0 || CVPixelBufferLockBaseAddress(dstPB, 0) != 0) {
        CVPixelBufferUnlockBaseAddress(srcPB, 1);
        CVPixelBufferUnlockBaseAddress(dstPB, 0);
        CFRel(dstPB);
        return NULL;
    }
    int videoRange = (fmt == FMT_420V);
    double lo = videoRange ? 16.0 : 0.0, hi = videoRange ? 235.0 : 255.0;
    UInt8 yLut[256], cbLut[256], crLut[256];
    for (int i = 0; i < 256; i++) {
        double x = (double)(i - lo) / (hi - lo);
        if (x < 0) x = 0; else if (x > 1) x = 1;
        yLut[i] = clamp255(lo + tone(x, strength) * (hi - lo));
    }
    double sat = 1.0 + 0.035 * strength;
    double cbGain = sat * (1.0 - 0.040 * strength * warmth);
    double crGain = sat * (1.0 + 0.030 * strength * warmth);
    for (int i = 0; i < 256; i++) {
        cbLut[i] = clamp255(128.0 + (i - 128.0) * cbGain);
        crLut[i] = clamp255(128.0 + (i - 128.0) * crGain);
    }
    double noiseAmp = 0.040 * grain * strength * (hi - lo);
    unsigned int seed = 0x2016cafeu + (unsigned int)((*frameCount) * 2654435761u);

    UInt8 *sY = (UInt8 *)CVPixelBufferGetBaseAddressOfPlane(srcPB, 0);
    UInt8 *dY = (UInt8 *)CVPixelBufferGetBaseAddressOfPlane(dstPB, 0);
    unsigned long sYs = CVPixelBufferGetBytesPerRowOfPlane(srcPB, 0);
    unsigned long dYs = CVPixelBufferGetBytesPerRowOfPlane(dstPB, 0);
    if (sY && dY) {
        for (unsigned long y = 0; y < h; y++) {
            UInt8 *sr = sY + y * sYs, *dr = dY + y * dYs;
            for (unsigned long x = 0; x < w; x++) {
                seed = seed * 1664525u + 1013904223u;
                double n = ((double)(seed >> 16) / 65535.0 - 0.5) * noiseAmp;
                int v = (int)yLut[sr[x]] + (int)(n + (n >= 0 ? 0.5 : -0.5));
                dr[x] = (UInt8)(v < 0 ? 0 : (v > 255 ? 255 : v));
            }
        }
    }
    unsigned long cHeight = h / 2, cWidth = w / 2;
    for (unsigned long p = 1; p <= 2; p++) {
        UInt8 *sp = (UInt8 *)CVPixelBufferGetBaseAddressOfPlane(srcPB, p);
        UInt8 *dp = (UInt8 *)CVPixelBufferGetBaseAddressOfPlane(dstPB, p);
        if (!sp || !dp) continue;
        unsigned long ss = CVPixelBufferGetBytesPerRowOfPlane(srcPB, p);
        unsigned long ds = CVPixelBufferGetBytesPerRowOfPlane(dstPB, p);
        UInt8 *lut = (p == 1) ? cbLut : crLut;
        for (unsigned long y = 0; y < cHeight; y++) {
            UInt8 *sr = sp + y * ss, *dr = dp + y * ds;
            for (unsigned long x = 0; x < cWidth; x++) dr[x] = lut[sr[x]];
        }
    }
    CVPixelBufferUnlockBaseAddress(srcPB, 1);
    CVPixelBufferUnlockBaseAddress(dstPB, 0);
    (*frameCount)++;
    return dstPB;
}

/* ---- Finished movie grading (AVAssetReader -> grade -> AVAssetWriter) ---- */

static const char *out_movie_path(char *buf, unsigned long len) {
    const char *td = getenv("TMPDIR");
    if (!td || !*td) td = "/tmp";
    snprintf(buf, len, "%s/retro16_out.mov", td);
    return buf;
}

static void retro_uncaught_exception(id ex) {
    if (!ex || !objc_msgSendFn) return;
    FILE *f = fopen("/tmp/retro16_video_fail", "w");
    if (f) { fwrite("1", 1, 1, f); fclose(f); }
    id reason = OBJC_MSG0(ex, "reason");
    const char *rs = reason ? ((const char *(*)(id, SEL))objc_msgSendFn)(reason, sel_registerName("UTF8String")) : NULL;
    char msg[320];
    snprintf(msg, sizeof(msg), "NSException: %s", rs ? rs : "(null)");
    logline(msg);
}

static id ns_str(const char *s) {
    CFStringRef cf = cstr(s);
    if (!cf) return NULL;
    return (id)(CFAutorelease ? CFAutorelease(cf) : cf);
}

static id ns_dict(const char *const *keys, id const *vals, unsigned int count) {
    id a = OBJC_MSG(objc_getClass("NSMutableArray"), "arrayWithCapacity:", (unsigned long)count);
    id b = OBJC_MSG(objc_getClass("NSMutableArray"), "arrayWithCapacity:", (unsigned long)count);
    for (unsigned int i = 0; i < count; i++) {
        OBJC_MSG(a, "addObject:", ns_str(keys[i]));
        OBJC_MSG(b, "addObject:", vals[i]);
    }
    return OBJC_MSG(objc_getClass("NSDictionary"), "dictionaryWithObjects:forKeys:", b, a);
}

static id spoof_video_metadata(id srcMeta) {
    if (!srcMeta || !objc_msgSendFn) return srcMeta;
    id arr = OBJC_MSG0(srcMeta, "mutableCopy");
    if (!arr) return srcMeta;
    long cnt = (long)(NSInteger)OBJC_MSG0(arr, "count");
    for (long i = 0; i < cnt; i++) {
        id item = OBJC_MSG(arr, "objectAtIndex:", (unsigned long)i);
        id key = item ? OBJC_MSG0(item, "key") : NULL;
        const char *ks = key ? ((const char *(*)(id, SEL))objc_msgSendFn)(key, sel_registerName("UTF8String")) : NULL;
        if (ks && strcmp(ks, "com.apple.quicktime.model") == 0) {
            id mitem = OBJC_MSG0(item, "mutableCopy");
            if (mitem) {
                OBJC_MSG(mitem, "setValue:", (id)cstr("iPhone 8"));
                OBJC_MSG(arr, "replaceObjectAtIndex:withObject:", (unsigned long)i, mitem);
                CFRel(mitem);
            }
        }
    }
    return arr;
}

static void grade_movie_path(const char *path, CFDictionaryRef prefs, char *outPath, unsigned long outLen) {
    out_movie_path(outPath, outLen);
    remove(outPath);
    if (!path || !objc_msgSendFn) return;
    logline("movie stage 1 urls");
    Class clsURL = objc_getClass("NSURL");
    id srcURL = OBJC_MSG(clsURL, "fileURLWithPath:", ns_str(path));
    id dstURL = OBJC_MSG(clsURL, "fileURLWithPath:", ns_str(outPath));
    if (!srcURL || !dstURL) { logline("movie urls failed"); return; }

    logline("movie stage 2 asset");
    id asset = OBJC_MSG(objc_getClass("AVURLAsset"), "assetWithURL:", srcURL);
    if (!asset) return;
    id vTracks = OBJC_MSG(asset, "tracksWithMediaType:", ns_str("vide"));
    unsigned long vCount = (unsigned long)(NSInteger)OBJC_MSG(vTracks, "count");
    if (!vCount) return;
    id vTrack = OBJC_MSG(vTracks, "objectAtIndex:", 0UL);

    id err = NULL;
    logline("movie stage 3 reader");
    id reader = OBJC_MSG(objc_getClass("AVAssetReader"), "assetReaderWithAsset:error:", asset, &err);
    if (!reader) { logline("movie reader failed"); return; }

    void *libCV2 = dlopen("/System/Library/Frameworks/CoreVideo.framework/CoreVideo", 2);
    CFStringRef fmtKey = libCV2 ? *(CFStringRef *)dlsym(libCV2, "kCVPixelBufferPixelFormatTypeKey") : NULL;
    if (!fmtKey) fmtKey = cstr("kCVPixelBufferPixelFormatTypeKey");
    id rSettings = OBJC_MSG(objc_getClass("NSDictionary"), "dictionaryWithObject:forKey:",
                            OBJC_MSG(objc_getClass("NSNumber"), "numberWithInt:", 0x34323066), /* '420f' */
                            (id)fmtKey);
    id rDesc = rSettings ? OBJC_MSG0(rSettings, "description") : NULL;
    const char *rStr = rDesc ? ((const char *(*)(id, SEL))objc_msgSendFn)(rDesc, sel_registerName("UTF8String")) : "(null)";
    id vMedia = OBJC_MSG0(vTrack, "mediaType");
    const char *vM = vMedia ? ((const char *(*)(id, SEL))objc_msgSendFn)(vMedia, sel_registerName("UTF8String")) : "(null)";
    char logbuf[256];
    snprintf(logbuf, sizeof(logbuf), "movie rSettings=%s media=%s", rStr ? rStr : "(null)", vM ? vM : "(null)");
    logline(logbuf);
    id rOut = OBJC_MSG(objc_getClass("AVAssetReaderTrackOutput"),
                       "assetReaderTrackOutputWithTrack:outputSettings:", vTrack, rSettings);
    if (!rOut || !OBJC_MSG(reader, "addOutput:", rOut)) { logline("movie reader output failed"); return; }

    /* Audio pass-through track, if present. */
    id aTracks = OBJC_MSG(asset, "tracksWithMediaType:", ns_str("soun"));
    unsigned long aCount = (unsigned long)(NSInteger)OBJC_MSG(aTracks, "count");
    id aTrack = aCount ? OBJC_MSG(aTracks, "objectAtIndex:", 0UL) : NULL;
    id aROut = NULL;
    if (aTrack) {
        aROut = OBJC_MSG(objc_getClass("AVAssetReaderTrackOutput"),
                         "assetReaderTrackOutputWithTrack:outputSettings:", aTrack, NULL);
        if (aROut) OBJC_MSG(reader, "addOutput:", aROut);
    }

    logline("movie stage 4a first frame");
    if (!OBJC_MSG(reader, "startReading")) { logline("movie reader start failed"); return; }
    void *firstBuf = (void *)OBJC_MSG0(rOut, "copyNextSampleBuffer");
    void *firstPB = firstBuf && CMSampleBufferGetImageBuffer ? CMSampleBufferGetImageBuffer(firstBuf) : NULL;
    if (!firstPB) {
        long st = (long)(NSInteger)OBJC_MSG0(reader, "status");
        id rerr = OBJC_MSG0(reader, "error");
        id desc = rerr ? OBJC_MSG0(rerr, "localizedDescription") : NULL;
        const char *ds = desc ? ((const char *(*)(id, SEL))objc_msgSendFn)(desc, sel_registerName("UTF8String")) : "(none)";
        char msg[256];
        snprintf(msg, sizeof(msg), "movie no frames buf=%p status=%ld err=%s", firstBuf, st, ds ? ds : "(null)");
        logline(msg);
        if (firstBuf) CFRel(firstBuf);
        return;
    }
    long long vw = (long long)CVPixelBufferGetWidth(firstPB);
    long long vh = (long long)CVPixelBufferGetHeight(firstPB);
    unsigned int pf = CVPixelBufferGetPixelFormatType ? CVPixelBufferGetPixelFormatType(firstPB) : 0;
    char dim[128];
    snprintf(dim, sizeof(dim), "movie frame=%lldx%lld fmt=0x%x", vw, vh, pf);
    logline(dim);
    vw &= ~1LL; vh &= ~1LL;

    void *libAVF = dlopen("/System/Library/Frameworks/AVFoundation.framework/AVFoundation", 2);
    CFStringRef kCodec = libAVF ? *(CFStringRef *)dlsym(libAVF, "AVVideoCodecKey") : NULL;
    CFStringRef kWidth = libAVF ? *(CFStringRef *)dlsym(libAVF, "AVVideoWidthKey") : NULL;
    CFStringRef kHeight = libAVF ? *(CFStringRef *)dlsym(libAVF, "AVVideoHeightKey") : NULL;
    id wSettings = OBJC_MSG0(objc_getClass("NSMutableDictionary"), "dictionary");
    OBJC_MSG(wSettings, "setObject:forKey:", ns_str("avc1"), (id)kCodec);
    OBJC_MSG(wSettings, "setObject:forKey:",
             OBJC_MSG(objc_getClass("NSNumber"), "numberWithLongLong:", vw), (id)kWidth);
    OBJC_MSG(wSettings, "setObject:forKey:",
             OBJC_MSG(objc_getClass("NSNumber"), "numberWithLongLong:", vh), (id)kHeight);
    id wDesc = OBJC_MSG0(wSettings, "description");
    const char *wStr = wDesc ? ((const char *(*)(id, SEL))objc_msgSendFn)(wDesc, sel_registerName("UTF8String")) : "(null)";
    char wlog[256];
    snprintf(wlog, sizeof(wlog), "movie wSettings=%s", wStr ? wStr : "(null)");
    logline(wlog);

    logline("movie stage 4b writer");
    CFStringRef qtType = libAVF ? *(CFStringRef *)dlsym(libAVF, "AVFileTypeQuickTimeMovie") : NULL;
    id writer = OBJC_MSG(objc_getClass("AVAssetWriter"), "assetWriterWithURL:fileType:error:",
                         dstURL, (id)(qtType ? qtType : (CFStringRef)ns_str("com.apple.quicktime-movie")), &err);
    if (!writer) { logline("movie writer failed"); CFRel(firstBuf); return; }
    id srcMeta = OBJC_MSG0(asset, "metadata");
    id finalMeta = (pref_bool(prefs, "SpoofiPhone8", 1)) ? spoof_video_metadata(srcMeta) : srcMeta;
    if (finalMeta) OBJC_MSG(writer, "setMetadata:", finalMeta);
    if (finalMeta != srcMeta && finalMeta) CFRel(finalMeta);
    logline("movie stage 4c video input");
    CFStringRef kMediaVide = libAVF ? *(CFStringRef *)dlsym(libAVF, "AVMediaTypeVideo") : NULL;
    CFStringRef kFileQT = libAVF ? *(CFStringRef *)dlsym(libAVF, "AVFileTypeQuickTimeMovie") : NULL;
    char syms[200];
    snprintf(syms, sizeof(syms), "movie syms media=%p file=%p cmFmt=%d",
             (void *)kMediaVide, (void *)kFileQT,
             firstBuf && CMSampleBufferGetFormatDescription ? (CMSampleBufferGetFormatDescription(firstBuf) ? 1 : 0) : -1);
    logline(syms);
    id wIn = OBJC_MSG(objc_getClass("AVAssetWriterInput"), "assetWriterInputWithMediaType:outputSettings:",
                      (id)(kMediaVide ? kMediaVide : (CFStringRef)ns_str("vide")), wSettings);
    if (!wIn) { logline("movie wIn NULL"); CFRel(firstBuf); return; }
    id wmType = OBJC_MSG0(wIn, "mediaType");
    const char *wmS = wmType ? ((const char *(*)(id, SEL))objc_msgSendFn)(wmType, sel_registerName("UTF8String")) : "(null)";
    char wmLog[160];
    snprintf(wmLog, sizeof(wmLog), "movie wIn mediaType=%s", wmS ? wmS : "(null)");
    logline(wmLog);
    OBJC_MSG(writer, "addInput:", wIn);
    id inputs = OBJC_MSG0(writer, "inputs");
    long inputCount = inputs ? (long)(NSInteger)OBJC_MSG0(inputs, "count") : -1;
    char ar[120];
    snprintf(ar, sizeof(ar), "movie writer inputs=%ld", inputCount);
    logline(ar);
    if (inputCount < 1) {
        long wst = (long)(NSInteger)OBJC_MSG0(writer, "status");
        id werr = OBJC_MSG0(writer, "error");
        id wd = werr ? OBJC_MSG0(werr, "localizedDescription") : NULL;
        const char *ws = wd ? ((const char *(*)(id, SEL))objc_msgSendFn)(wd, sel_registerName("UTF8String")) : "(none)";
        char msg[300];
        snprintf(msg, sizeof(msg), "movie addInput failed status=%ld err=%s", wst, ws ? ws : "(null)");
        logline(msg);
        CFRel(firstBuf);
        return;
    }
    OBJC_MSG(wIn, "setExpectsMediaDataInRealTime:", (long long)1);
    int pfVal = (int)FMT_420F;
    CFNumberRef pfNum = CFNumCreate ? CFNumCreate(0, kCFNumberSInt32Type, &pfVal) : NULL;
    id attrs = (pfNum && fmtKey)
        ? OBJC_MSG(objc_getClass("NSDictionary"), "dictionaryWithObject:forKey:", (id)pfNum, (id)fmtKey)
        : NULL;
    id adaptor = OBJC_MSG(objc_getClass("AVAssetWriterInputPixelBufferAdaptor"),
                          "assetWriterInputPixelBufferAdaptorWithAssetWriterInput:sourcePixelBufferAttributes:",
                          wIn, attrs);
    if (pfNum) CFRel(pfNum);
    void *pool = adaptor ? OBJC_MSG0(adaptor, "pixelBufferPool") : NULL;
    char apm[160];
    snprintf(apm, sizeof(apm), "movie adaptor=%d pool=%d fmtKey=%d pfNum=%d attrs=%d",
             adaptor ? 1 : 0, pool ? 1 : 0, fmtKey ? 1 : 0, pfNum ? 1 : 0, attrs ? 1 : 0);
    logline(apm);
    logline("movie stage 4d audio input");
    void *firstAudioBuf = NULL;
    id aWIn = NULL;
    CFStringRef kMediaAudio = libAVF ? *(CFStringRef *)dlsym(libAVF, "AVMediaTypeAudio") : NULL;
    if (aROut) {
        firstAudioBuf = (void *)OBJC_MSG0(aROut, "copyNextSampleBuffer");
        id aFmt = firstAudioBuf && CMSampleBufferGetFormatDescription
            ? (id)CMSampleBufferGetFormatDescription(firstAudioBuf) : NULL;
        aWIn = aFmt
            ? OBJC_MSG(objc_getClass("AVAssetWriterInput"),
                       "assetWriterInputWithMediaType:outputSettings:sourceFormatHint:",
                       (id)(kMediaAudio ? kMediaAudio : (CFStringRef)ns_str("soun")), NULL, aFmt)
            : NULL;
        if (aWIn) {
            OBJC_MSG(aWIn, "setExpectsMediaDataInRealTime:", (long long)1);
            OBJC_MSG(writer, "addInput:", aWIn);
        } else { logline("movie audio input unavailable"); firstAudioBuf = NULL; }
    }

    logline("movie stage 5 frames");
    OBJC_MSG(writer, "startWriting");
    long wst = (long)(NSInteger)OBJC_MSG0(writer, "status");
    if (wst != 1) {
        id werr = OBJC_MSG0(writer, "error");
        id wd = werr ? OBJC_MSG0(werr, "localizedDescription") : NULL;
        const char *ws = wd ? ((const char *(*)(id, SEL))objc_msgSendFn)(wd, sel_registerName("UTF8String")) : "(none)";
        char m[320];
        snprintf(m, sizeof(m), "movie writer start failed status=%ld err=%s", wst, ws ? ws : "(null)");
        logline(m);
        CFRel(firstBuf);
        return;
    }
    /* CMTime (24 bytes) is passed by pointer on arm64; use CoreMedia's kCMTimeZero. */
    const void *cmZero = libCM ? dlsym(libCM, "kCMTimeZero") : NULL;
    struct { long long value; int timescale; unsigned int flags; long long epoch; } localZero = {0, 0, 1, 0};
    OBJC_MSG(writer, "startSessionAtSourceTime:", (id)(cmZero ? cmZero : (const void *)&localZero));

    SEL selReady = sel_registerName("isReadyForMoreMediaData");
    Method mReady = class_getInstanceMethodFn(objc_getClass("AVAssetWriterInput"), selReady);
    BOOL (*isReady)(id, SEL) = mReady ? (BOOL (*)(id, SEL))method_getImplementationFn(mReady) : NULL;
    if (!pool && adaptor) {
        pool = OBJC_MSG0(adaptor, "pixelBufferPool");
        logline(pool ? "movie pool created after startWriting" : "movie pool still NULL after startWriting");
    }
    if (!pool && CVPixelBufferPoolCreate && fmtKey) {
        CFStringRef kw = libCV ? *(CFStringRef *)dlsym(libCV, "kCVPixelBufferWidthKey") : NULL;
        CFStringRef kh = libCV ? *(CFStringRef *)dlsym(libCV, "kCVPixelBufferHeightKey") : NULL;
        int pf420 = (int)FMT_420F;
        CFNumberRef npf = CFNumCreate ? CFNumCreate(0, kCFNumberSInt32Type, &pf420) : NULL;
        long long lw = (long long)CVPixelBufferGetWidth(firstPB);
        long long lh = (long long)CVPixelBufferGetHeight(firstPB);
        id pa = OBJC_MSG(objc_getClass("NSMutableDictionary"), "dictionary");
        if (npf) OBJC_MSG(pa, "setObject:forKey:", (id)npf, (id)fmtKey);
        if (kw) OBJC_MSG(pa, "setObject:forKey:",
                         OBJC_MSG(objc_getClass("NSNumber"), "numberWithLongLong:", lw), (id)kw);
        if (kh) OBJC_MSG(pa, "setObject:forKey:",
                         OBJC_MSG(objc_getClass("NSNumber"), "numberWithLongLong:", lh), (id)kh);
        int pr = CVPixelBufferPoolCreate(NULL, pa, NULL, &pool);
        char pm[120];
        snprintf(pm, sizeof(pm), "movie own pool ret=%d pool=%d", pr, pool ? 1 : 0);
        logline(pm);
        if (npf) CFRel(npf);
    }
    unsigned long frames = 0;
    void *sbuf = firstBuf;
    while (1) {
        if (!sbuf) break;
        if (isReady) {
            int spins = 0;
            while (!isReady(wIn, selReady) && spins++ < 2000) usleep(500);
        }
        if (pool) {
            void *srcPB = CMSampleBufferGetImageBuffer ? CMSampleBufferGetImageBuffer(sbuf) : NULL;
            unsigned char timing[72];
            if (srcPB && CMSampleBufferGetSampleTimingInfo &&
                CMSampleBufferGetSampleTimingInfo(sbuf, 0, timing) == 0) {
                struct { long long value; int timescale; unsigned int flags; long long epoch; } pts;
                __builtin_memcpy(&pts, timing + 24, 24);
                void *dstPB = grade_pb_into_pool(srcPB, pool, prefs, &frames);
                if (dstPB) {
                    long ar = (long)(NSInteger)OBJC_MSG(adaptor, "appendPixelBuffer:withPresentationTime:",
                                                        dstPB, (id)&pts);
                    if (frames <= 1) {
                        char am[100];
                        snprintf(am, sizeof(am), "movie first adaptor append=%ld", ar);
                        logline(am);
                    }
                    CFRel(dstPB);
                }
            }
        }
        CFRel(sbuf);
        sbuf = (void *)OBJC_MSG0(rOut, "copyNextSampleBuffer");
    }

    logline("movie stage 6 audio/finish");
    if (aROut && aWIn) {
        SEL selAReady = sel_registerName("isReadyForMoreMediaData");
        Method mAReady = class_getInstanceMethodFn(objc_getClass("AVAssetWriterInput"), selAReady);
        BOOL (*aReady)(id, SEL) = mAReady ? (BOOL (*)(id, SEL))method_getImplementationFn(mAReady) : NULL;
        void *asbuf = firstAudioBuf;
        while (1) {
            if (!asbuf) break;
            int audioReady = 1;
            if (aReady) {
                int spins = 0;
                while (!aReady(aWIn, selAReady) && spins++ < 10000) usleep(500);
                audioReady = aReady(aWIn, selAReady);
            }
            if (audioReady) OBJC_MSG(aWIn, "appendSampleBuffer:", asbuf);
            CFRel(asbuf);
            asbuf = (void *)OBJC_MSG0(aROut, "copyNextSampleBuffer");
        }
        OBJC_MSG(aWIn, "markAsFinished");
    } else if (firstAudioBuf) {
        CFRel(firstAudioBuf);
    }
    OBJC_MSG(wIn, "markAsFinished");
    BOOL (*finishWriting)(id, SEL) = (BOOL (*)(id, SEL))method_getImplementationFn(
        class_getInstanceMethodFn(objc_getClass("AVAssetWriter"), sel_registerName("finishWriting")));
    int ok = finishWriting ? finishWriting(writer, sel_registerName("finishWriting")) : 0;
    long finStatus = (long)(NSInteger)OBJC_MSG(writer, "status");
    id werr = OBJC_MSG0(writer, "error");
    id wd = werr ? OBJC_MSG0(werr, "localizedDescription") : NULL;
    const char *ws = wd ? ((const char *(*)(id, SEL))objc_msgSendFn)(wd, sel_registerName("UTF8String")) : "(none)";
    char msg[400];
    snprintf(msg, sizeof(msg), "movie frames=%lu finish=%d status=%ld err=%s", frames, ok, finStatus, ws ? ws : "(null)");
    logline(msg);

    if (ok && frames > 0) {
        logline("movie graded");
    } else {
        remove(outPath);
    }
}

/* ---- ObjC runtime hooks ---- */

static IMP origSetHDRMode = NULL;
static IMP origIsModernHDR = NULL;
static IMP origIsSmartHDR = NULL;
static IMP origIsBackSmartHDR = NULL;
static IMP origIsFrontSmartHDR = NULL;
static IMP origFileDataRep = NULL;
static IMP origAppendSampleBuffer = NULL;
static IMP origStartRecording = NULL;
static IMP origFinishRecording = NULL;
static IMP origCapturePhoto = NULL;
static int delegateHooked = 0;
static unsigned long videoFramesGraded = 0;

static void hook_setHDRMode(id self, SEL _cmd, long long mode) {
    CFDictionaryRef prefs = load_tweak_prefs();
    int enabled = pref_bool(prefs, "Enabled", 0);
    int classic = pref_bool(prefs, "ClassicHDR", 1);
    if (enabled && classic) {
        mode = (long long)pref_double(prefs, "HDRModeValue", 0.0);
    }
    if (prefs) CFRel(prefs);
    ((void (*)(id, SEL, long long))origSetHDRMode)(self, _cmd, mode);
}

static int hook_modernHDR(id self, SEL _cmd) {
    CFDictionaryRef prefs = load_tweak_prefs();
    int enabled = pref_bool(prefs, "Enabled", 0), classic = pref_bool(prefs, "ClassicHDR", 1);
    if (prefs) CFRel(prefs);
    return (enabled && classic) ? 0 : ((int (*)(id, SEL))origIsModernHDR)(self, _cmd);
}
static int hook_smartHDR(id self, SEL _cmd) {
    CFDictionaryRef prefs = load_tweak_prefs();
    int enabled = pref_bool(prefs, "Enabled", 0), classic = pref_bool(prefs, "ClassicHDR", 1);
    if (prefs) CFRel(prefs);
    return (enabled && classic) ? 0 : ((int (*)(id, SEL))origIsSmartHDR)(self, _cmd);
}
static int hook_backSmartHDR(id self, SEL _cmd) {
    CFDictionaryRef prefs = load_tweak_prefs();
    int enabled = pref_bool(prefs, "Enabled", 0), classic = pref_bool(prefs, "ClassicHDR", 1);
    if (prefs) CFRel(prefs);
    return (enabled && classic) ? 0 : ((int (*)(id, SEL))origIsBackSmartHDR)(self, _cmd);
}
static int hook_frontSmartHDR(id self, SEL _cmd) {
    CFDictionaryRef prefs = load_tweak_prefs();
    int enabled = pref_bool(prefs, "Enabled", 0), classic = pref_bool(prefs, "ClassicHDR", 1);
    if (prefs) CFRel(prefs);
    return (enabled && classic) ? 0 : ((int (*)(id, SEL))origIsFrontSmartHDR)(self, _cmd);
}

/* AVCapturePhoto -isRawPhoto uses an ObjC BOOL; call via IMP. */
static int photo_is_raw(id self, SEL cmd) {
    Class cls = objc_getClass("AVCapturePhoto");
    Method m = class_getInstanceMethod(cls, sel_registerName("isRawPhoto"));
    if (!m) return 0;
    return ((int (*)(id, SEL))method_getImplementation(m))(self, cmd);
}

static CFDataRef hook_fileDataRep(id self, SEL _cmd) {
    CFDataRef orig = ((CFDataRef (*)(id, SEL))origFileDataRep)(self, _cmd);
    CFDictionaryRef prefs = load_tweak_prefs();
    int enabled = pref_bool(prefs, "Enabled", 0);
    char msg[160];
    snprintf(msg, sizeof(msg), "fileDataRep orig=%lu enabled=%d", orig ? CFDataGetLength(orig) : 0UL, enabled);
    logline(msg);
    if (!enabled || !orig || photo_is_raw(self, sel_registerName("isRawPhoto"))) {
        if (prefs) CFRel(prefs);
        return orig;
    }
    CFDataRef graded = grade_jpeg_data(orig, prefs);
    snprintf(msg, sizeof(msg), "graded=%lu", graded ? CFDataGetLength(graded) : 0UL);
    logline(msg);
    if (prefs) CFRel(prefs);
    if (!graded) return orig;
    Class nsobjc = objc_getClass("NSObject");
    Method autoreleaseMethod = nsobjc ? class_getInstanceMethod(nsobjc, sel_registerName("autorelease")) : NULL;
    if (autoreleaseMethod) {
        return ((CFDataRef (*)(id, SEL))method_getImplementation(autoreleaseMethod))((id)graded, sel_registerName("autorelease"));
    }
    return graded;
}

static int hook_appendSampleBuffer(id self, SEL _cmd, void *sampleBuffer) {
    void *appendBuf = sampleBuffer;
    if (sampleBuffer && CMSampleBufferGetImageBuffer) {
        CFDictionaryRef prefs = load_tweak_prefs();
        int enabled = pref_bool(prefs, "Enabled", 0);
        if (enabled) {
            unsigned long before = videoFramesGraded;
            appendBuf = grade_sample_buffer(sampleBuffer, prefs, &videoFramesGraded);
            if ((videoFramesGraded / 60) > (before / 60)) {
                char msg[96];
                snprintf(msg, sizeof(msg), "video frames graded=%lu", videoFramesGraded);
                logline(msg);
            }
        }
        if (prefs) CFRel(prefs);
    }
    int r = ((int (*)(id, SEL, void *))origAppendSampleBuffer)(self, _cmd, appendBuf);
    if (appendBuf != sampleBuffer) CFRel(appendBuf);
    return r;
}

static void hook_finishRecording(id self, SEL _cmd, id output, id url, id connections, id error) {
    id finalURL = url;
    char outPath[512];
    if (url) {
        id nsPath = OBJC_MSG(url, "path");
        const char *path = nsPath ? ((const char *(*)(id, SEL))objc_msgSendFn)(nsPath, sel_registerName("UTF8String")) : NULL;
        if (path) {
            CFDictionaryRef prefs = load_tweak_prefs();
            FILE *flag = fopen("/tmp/retro16_video_fail", "r");
            if (flag) {
                fclose(flag);
                logline("movie grading disabled after prior exception");
            } else if (prefs && pref_bool(prefs, "Enabled", 0)) {
                char msg[256];
                snprintf(msg, sizeof(msg), "grading movie %s", path);
                logline(msg);
                grade_movie_path(path, prefs, outPath, sizeof(outPath));
                FILE *ok = fopen(outPath, "r");
                if (ok) {
                    fclose(ok);
                    finalURL = OBJC_MSG(objc_getClass("NSURL"), "fileURLWithPath:", ns_str(outPath));
                }
            }
            if (prefs) CFRel(prefs);
        }
    }
    ((void (*)(id, SEL, id, id, id, id))origFinishRecording)(self, _cmd, output, finalURL, connections, error);
}

static void hook_startRecording(id self, SEL _cmd, void *url, id delegate) {
    logline("movie recording started");
    if (delegate && !delegateHooked) {
        Class dcls = object_getClassFn ? object_getClassFn(delegate) : NULL;
        if (dcls) {
            const char *cname = class_getNameFn ? class_getNameFn(dcls) : "?";
            char msg[160];
            snprintf(msg, sizeof(msg), "recording delegate=%s", cname ? cname : "?");
            logline(msg);
            SEL fin = sel_registerName("captureOutput:didFinishRecordingToOutputFileAtURL:fromConnections:error:");
            Method m = class_getInstanceMethodFn(dcls, fin);
            if (m) {
                origFinishRecording = method_getImplementationFn(m);
                method_setImplementationFn(m, (IMP)hook_finishRecording);
                delegateHooked = 1;
                logline("hooked recording finish delegate");
            }
        }
    }
    ((void (*)(id, SEL, void *, id))origStartRecording)(self, _cmd, url, delegate);
}

static void hook_capturePhoto(id self, SEL _cmd, id settings, id delegate) {
    logline("shutter capturePhotoWithSettings called");
    ((void (*)(id, SEL, id, id))origCapturePhoto)(self, _cmd, settings, delegate);
}

static void hook_method(const char *clsName, const char *selName, IMP replacement, IMP *save) {
    Class cls = objc_getClass(clsName);
    if (!cls) {
        char msg[128];
        snprintf(msg, sizeof(msg), "hook %s: class not loaded", clsName);
        logline(msg);
        return;
    }
    Method m = class_getInstanceMethod(cls, sel_registerName(selName));
    if (!m) {
        char msg[128];
        snprintf(msg, sizeof(msg), "hook %s.%s: selector missing", clsName, selName);
        logline(msg);
        return;
    }
    *save = method_getImplementation(m);
    method_setImplementation(m, replacement);
    char msg[128];
    snprintf(msg, sizeof(msg), "hooked %s.%s", clsName, selName);
    logline(msg);
}

__attribute__((constructor)) static void retro16_init(void) {
    if (!load_syms()) { logline("symbol load FAILED"); return; }
    const char *proc = getprogname();
    logline(proc ? proc : "unknown");
    void *lf = dlopen("/System/Library/Frameworks/Foundation.framework/Foundation", 2);
    void (*setExc)(void (*)(id)) = lf ? (void (*)(void (*)(id)))dlsym(lf, "NSSetUncaughtExceptionHandler") : NULL;
    if (!setExc) setExc = (void (*)(void (*)(id)))dlsym((void *)0, "NSSetUncaughtExceptionHandler");
    if (setExc) { setExc(retro_uncaught_exception); logline("exception handler set"); }
    else logline("no exception handler");

    if (proc && strcmp(proc, "applecamerad") == 0) {
        /* applecamerad is unsandboxed: mirror Settings prefs to JB path for sandboxed Camera. */
        copy_file(PREFS_MOBILE, PREFS_JB);
    }
    CFDictionaryRef prefs = load_tweak_prefs();
    logline(prefs ? "prefs loaded" : "prefs NULL");
    if (prefs && proc && strcmp(proc, "applecamerad") == 0) {
        sync_isp_prefs(prefs);
        logline("ISP prefs synced");
    }
    if (prefs) CFRel(prefs);

    if (proc && (strcmp(proc, "Camera") == 0 || strcmp(proc, "mediaserverd") == 0)) {
        hook_method("AVCapturePhotoSettings", "setHDRMode:", (IMP)hook_setHDRMode, &origSetHDRMode);
        hook_method("CAMCaptureCapabilities", "isModernHDRSupported", (IMP)hook_modernHDR, &origIsModernHDR);
        hook_method("CAMCaptureCapabilities", "isSmartHDRSupported", (IMP)hook_smartHDR, &origIsSmartHDR);
        hook_method("CAMCaptureCapabilities", "isBackSmartHDRSupported", (IMP)hook_backSmartHDR, &origIsBackSmartHDR);
        hook_method("CAMCaptureCapabilities", "isFrontSmartHDRSupported", (IMP)hook_frontSmartHDR, &origIsFrontSmartHDR);
        hook_method("AVCapturePhoto", "fileDataRepresentation", (IMP)hook_fileDataRep, &origFileDataRep);
        hook_method("AVCapturePhotoOutput", "capturePhotoWithSettings:delegate:", (IMP)hook_capturePhoto, &origCapturePhoto);
        hook_method("AVAssetWriterInput", "appendSampleBuffer:", (IMP)hook_appendSampleBuffer, &origAppendSampleBuffer);
        hook_method("AVCaptureMovieFileOutput", "startRecordingToOutputFileURL:recordingDelegate:", (IMP)hook_startRecording, &origStartRecording);
        logline("camera hooks installed");
    }
    logline("ready");
}

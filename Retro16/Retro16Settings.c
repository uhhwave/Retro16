/* Retro16Settings — minimal PSListController subclass for PreferenceLoader. */
extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);

typedef struct objc_object *id;
typedef struct objc_class *Class;
typedef void *SEL;
typedef void *IMP;

extern Class objc_getClass(const char *);
extern Class objc_allocateClassPair(Class, const char *, unsigned long);
extern void objc_registerClassPair(Class);
extern int class_addMethod(Class, SEL, IMP, const char *);
extern SEL sel_registerName(const char *);

extern void *CFStringCreateWithCString(void *, const char *, unsigned int);
extern void *CFAutorelease(void *);
extern long write(int, const void *, unsigned long);
extern void *fopen(const char *, const char *);
extern unsigned long fwrite(const void *, unsigned long, unsigned long, void *);
extern int fclose(void *);
extern int snprintf(char *, unsigned long, const char *, ...);

static void slog(const char *s) {
    unsigned long n = 0;
    while (s[n]) n++;
    void *f = fopen("/tmp/retro16_settings.log", "a");
    if (f) { fwrite("[Retro16Settings] ", 1, 18, f); fwrite(s, 1, n, f); fwrite("\n", 1, 1, f); fclose(f); }
}

static id (*objc_msgSend4)(id, SEL, id, id, id) = 0;
extern void *(*CFBundleGetBundleWithIdentifier)(void *);

static id retro_specifiers(id self, SEL cmd) {
    slog("specifiers called");
    if (!objc_msgSend4) {
        void *libObjC = dlopen("/usr/lib/libobjc.A.dylib", 2);
        objc_msgSend4 = libObjC ? (id (*)(id, SEL, id, id, id))dlsym(libObjC, "objc_msgSend") : 0;
        void *libCF = dlopen("/System/Library/Frameworks/CoreFoundation.framework/CoreFoundation", 2);
        CFBundleGetBundleWithIdentifier = libCF
            ? (void *(*)(void *))dlsym(libCF, "CFBundleGetBundleWithIdentifier") : 0;
    }
    if (!objc_msgSend4) { slog("objc_msgSend missing"); return 0; }
    void *rootName = CFStringCreateWithCString(0, "Root", 0x08000100);
    void *bid = CFStringCreateWithCString(0, "com.wave.retro16.settings", 0x08000100);
    if (!rootName || !bid) { slog("strings NULL"); return 0; }
    CFAutorelease(rootName);
    CFAutorelease(bid);
    void *bundle = CFBundleGetBundleWithIdentifier ? CFBundleGetBundleWithIdentifier(bid) : 0;
    if (!bundle) { slog("bundle NULL"); return 0; }
    id r = objc_msgSend4(self, sel_registerName("loadSpecifiersFromPlistName:target:bundle:"),
                         (id)rootName, self, (id)bundle);
    slog(r ? "loadSpecifiers(bundle) returned non-NULL" : "loadSpecifiers(bundle) returned NULL");
    return r;
}

__attribute__((constructor)) static void retro_settings_init(void) {
    slog("constructor enter");
    Class ps = objc_getClass("PSListController");
    if (!ps) { slog("PSListController missing"); return; }
    if (objc_getClass("Retro16SettingsController")) { slog("class already exists"); return; }
    Class cls = objc_allocateClassPair(ps, "Retro16SettingsController", 0);
    if (!cls) { slog("allocateClassPair failed"); return; }
    class_addMethod(cls, sel_registerName("specifiers"), (IMP)retro_specifiers, "@@:");
    objc_registerClassPair(cls);
    slog("class registered");
}

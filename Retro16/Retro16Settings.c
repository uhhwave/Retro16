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

static id (*objc_msgSend3)(id, SEL, id, id) = 0;

static id retro_specifiers(id self, SEL cmd) {
    if (!objc_msgSend3) {
        void *libObjC = dlopen("/usr/lib/libobjc.A.dylib", 2);
        objc_msgSend3 = libObjC ? (id (*)(id, SEL, id, id))dlsym(libObjC, "objc_msgSend") : 0;
    }
    if (!objc_msgSend3) return 0;
    void *rootName = CFStringCreateWithCString(0, "Root", 0x08000100);
    if (!rootName) return 0;
    CFAutorelease(rootName);
    return objc_msgSend3(self, sel_registerName("loadSpecifiersFromPlistName:target:"),
                         (id)rootName, self);
}

__attribute__((constructor)) static void retro_settings_init(void) {
    Class ps = objc_getClass("PSListController");
    if (!ps) return;
    if (objc_getClass("Retro16SettingsController")) return;
    Class cls = objc_allocateClassPair(ps, "Retro16SettingsController", 0);
    if (!cls) return;
    class_addMethod(cls, sel_registerName("specifiers"), (IMP)retro_specifiers, "@@:");
    objc_registerClassPair(cls);
}

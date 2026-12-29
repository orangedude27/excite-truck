// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef struct {
    void *data;
    int count;
    int capacity;
    int storage[0x150];
} StaticList48;

typedef struct {
    void *data;
    int count;
    int capacity;
    int storage[16];
} StaticList16;

int sFontObj1DtorLink[3] = {0};
static StaticList48 sObj1 = {0};
static int sDtorLink2[3] = {0};
static StaticList16 sObj2 = {0};
extern __declspec(section ".sdata") char sFontDtorRecord[];
extern __declspec(section ".sdata") unsigned short lbl_8055F040;
extern __declspec(section ".sdata") unsigned short lbl_8055F042;
extern __declspec(section ".sdata") unsigned short lbl_8055F044;
extern __declspec(section ".sdata") unsigned int grayFontTemplateWord;
extern __declspec(section ".sdata") unsigned int savedFontTemplateWord;
extern __declspec(section ".sdata") unsigned int fontTemplateWord;
void fn_8000D838(char *);
void clearAndFreeStaticObject(void);
void destroyStaticObject(void);
void __register_global_object(void *, void (*)(void), void *);

#pragma push
#pragma scheduling 603
/* Static initializer for the font/text module: registers the sFontDtorRecord destructor record, seeds two static object lists (48- and 16-entry) with their cleanup registrations, and sets the default font template color words (opaque black, gray 0x7F000000). */ void initFontGlobalStatics(void)
{
    fn_8000D838(sFontDtorRecord);

    sObj1.data = sObj1.storage;
    lbl_8055F040 = 0x100;
    lbl_8055F042 = 0x405;
    lbl_8055F044 = 0x401;
    grayFontTemplateWord = 0x7F000000;
    savedFontTemplateWord = 0xFF000000;
    sObj1.capacity = 0x30;
    sObj1.count = 0;
    __register_global_object(&sObj1, clearAndFreeStaticObject, sFontObj1DtorLink);

    sObj2.data = sObj2.storage;
    sObj2.count = 0;
    sObj2.capacity = 0x10;
    __register_global_object(&sObj2, destroyStaticObject, sDtorLink2);
    fontTemplateWord = 0xFF000000;
}
#pragma pop

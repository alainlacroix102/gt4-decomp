/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 14 of 146 instructions differ. Not part of the build.
 *
 * GT4MC file: picks the first free save slot number (0..998) and names the file after it.
 * The kind character from the file's virtual slot 24 selects the directory pattern
 * (func_001CD580); the device lists that directory 16 entries at a time (getdir) until a short
 * page, and fails (returns 0) when the device reports an error. Each entry's name is parsed into
 * a stamp (func_001CBEB0) whose slot number marks a bit in a 999-bit map; the first clear bit
 * (0 when all 999 are taken) is stored into the slot field (bits 32..48) of *out, and the file
 * name at +0x24 is then built from the stamp and the kind (func_001CD8A0).
 * Remaining: register choice around the slot-field merge. The original's last `and` keeps the mask as
 * its first operand; cse always puts a known constant second. Building the field bits in an
 * accumulating temporary (bits = mask; bits &= id << 32) reaches 1 of 146, but that temporary only
 * steers allocation, so it is not used.
 */
typedef int s32;
typedef unsigned int u32;

/* PlayStation2::MemoryCard::Entry: one directory entry as the device lists it (0x40 bytes). */
struct Entry {
    char pad0[0x1C];
    char name[0x24];
};

/* The 64-bit file stamp; bits 32..48 hold the save slot number. */
struct Stamp {
    long v;
    int id() const { return (int)(v >> 32) & 0x1FFFF; }
    void setId(long id) { v = (v & ~0x1FFFF00000000l) | ((id << 32) & 0x1FFFF00000000l); }
};

class Device {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int status();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual int getdir(const char *path, Entry *list, int start, int count);
};

class File {
public:
    char pad0[0x24];
    char name[0x24];
    unsigned short flags;
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual int kind();
};

extern "C" void func_001CD580(char *buf, int c);
extern "C" void *func_005A48D8(void *dst, s32 c, u32 n);
extern "C" Stamp func_001CBEB0(char *name);
extern "C" void func_001CD8A0(Stamp id, s32 kind, char *out);

extern "C" s32 func_001CD5F8(File *self, Device *dev, Stamp *out)
{
    char path[0x30];
    unsigned char used[0x80];
    Entry list[16];

    func_001CD580(path, self->kind());
    func_005A48D8(used, 0, 0x7D);
    used[0x7C] = 0;
    s32 start = 0;
    s32 n;
    do {
        n = dev->getdir(path, list, start, 16);
        if (dev->status()) return 0;
        for (s32 j = 0; j < n; j++) {
            s32 k = func_001CBEB0(list[j].name).id();
            if (k < 999) used[(u32)k >> 3] |= 1 << (k & 7);
        }
        start += n;
    } while (n >= 16);
    s32 i = 0;
    while (used[i] == 0xFF) i++;
    s32 bits = used[i];
    i <<= 3;
    while (bits & 1) {
        bits >>= 1;
        i++;
    }
    long id = i;
    if (id >= 999) id = 0;
    out->setId(id);
    func_001CD8A0(*out, self->kind(), self->name);
    return 1;
}

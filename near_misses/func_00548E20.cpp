/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 4 of 97 instructions differ. Not part of the build.
   The volume space size is read with a one-instruction ulw (asm), which is the only way found to keep
   the original's separate addiu base for the unaligned lwl/lwr pair; C spellings fold it into 0x53(s0).
   Remaining: size and hi(D_006C83D8) swap s2/s4 (global-alloc priority 666 vs 652). Splitting the read
   into separate lwl and lwr asm statements gives 2, but only by changing the schedule. */
/* Scans the ISO9660 volume descriptors starting at sector base + 16. Each sector is read with
   func_00548A80 and must carry the "CD001" identifier (D_006C83D8, compared by func_00594470).
   Boot, supplementary and partition descriptors are skipped. On the primary volume descriptor the
   volume space size (little-endian half, read unaligned) and the root directory record are copied
   out, the sector and the descriptor's checksum (func_00548D20) are stored in D_0086CD40/D_0086CD44
   and, for base 0, passed on to func_005485D8; returns 1. The set terminator, an unknown type, a
   failed read or a bad identifier return 0. */
struct DirRecord {
    char data[34];
};

struct VolumeDescriptor {
    unsigned char type;
    char id[5];
    char pad6[0x4A];
    unsigned char volumeSpaceSize[8];
    char pad58[0x44];
    DirRecord root;
};

extern "C" VolumeDescriptor *func_00548A80(int sector, int flag);
extern "C" int func_00594470(const void *a, const char *b, int n);
extern "C" int func_00548D20(VolumeDescriptor *pvd);
extern "C" void func_005485D8(int sector, int sum);
extern "C" const char D_006C83D8[];
extern "C" int D_0086CD40;
extern "C" int D_0086CD44;

/* Unaligned little-endian 32-bit load. */
static inline int ReadLE32(const void *p)
{
    int v;
    __asm__("ulw %0, 0(%1)" : "=&r"(v) : "r"(p));
    return v;
}

extern "C" int func_00548E20(int *size, DirRecord *root, int base)
{
    int sector;
    VolumeDescriptor *p;
    for (sector = base + 16;; sector++) {
        p = func_00548A80(sector, 0);
        if (p == 0) return 0;
        if (func_00594470(p->id, D_006C83D8, 5)) return 0;
        switch (p->type) {
        case 0: case 2: case 3:
            continue;
        case 1:
            *size = ReadLE32(p->volumeSpaceSize);
            *root = p->root;
            D_0086CD40 = sector;
            D_0086CD44 = func_00548D20(p);
            if (base == 0) func_005485D8(D_0086CD40, D_0086CD44);
            return 1;
        case 0xFF:
            return 0;
        default:
            return 0;
        }
    }
}

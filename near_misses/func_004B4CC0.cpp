/* NOT MATCHING: 20 of 100 instructions differ. Not part of the build.
   Remaining: the clause copy loop. In the original, gcc's loop optimiser left it untouched: the text
   pointer at +0x18 is reloaded and pos*2+text and j*2+dst are computed every iteration, with no
   pointer induction. The same loop written with if/goto gives identical code apart from the loop's
   alignment nop; no natural for/while form found does this. */
/* Copies the text of one conversion clause into dst (UTF-16, zero-terminated). The idle block
   (1 - current) of the object lists clause entries; the scan adds up the lengths of the type-2
   entries in front of the first entry of type 3, 4 or 5, which gives the clause's start in the
   text at +0x18. The whole text is first fetched into a local buffer with func_004B4CA0; when
   the record's length is not positive, that whole text is copied to dst instead. */
typedef unsigned short u16;
struct Entry { signed char type; signed char len; short c; short start; short end; };
struct Block { int state; int kind; char pad[0x20c]; int count; Entry entries[64]; int pending; };
struct Self { char p0[0x18]; u16 *text; char p1c[4]; Block blocks[2]; int current; };
static inline bool isType(Entry *e, int type) { return e->type == type; }
extern "C" void func_004B4CA0(Self *, u16 *, int) throw();
extern "C" void func_004B4CC0(Self *self, Entry *rec, u16 *dst, int size) {
    u16 buf[256];
    Block *b = &self->blocks[1 - self->current];
    int skip = 0;
    for (int i = 0; i < b->count; i++) {
        Entry *e = &b->entries[i];
        if (isType(e, 3) || isType(e, 4) || isType(e, 5)) break;
        if (isType(e, 2)) skip += e->len;
    }
    func_004B4CA0(self, buf, 0x100);
    if (rec->len > 0) {
        int pos = 0;
        for (int k = 0; k < skip; k++) pos++;
        int j = 0;
        for (int i = 0; i < rec->len; i++) dst[j++] = self->text[pos++];
        dst[j] = 0;
    } else {
        u16 *s = buf;
        u16 *d = dst;
        while ((*d++ = *s++) != 0) ;
    }
}

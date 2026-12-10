/* compiler: ee-gcc2.96-nogcse */
/*
 * Validates the index (func_00435768 / func_004354F8) when it is non-negative, builds a local
 * Obj (func_0043DC20, same layout and inline destructor as func_001CE578), runs func_001CEEC0
 * on it and, when that reports an error, returns it; otherwise calls func_00435388. The Obj
 * destructor (vtable D_00688280, three 0x178-byte elements destroyed in reverse with
 * func_00444210(e, 2), base func_0043A408) runs on both exits.
 *
 * What decides the shape: func_001CEEC0 returns a one-int struct by value (Result, as in
 * func_001CFFF8 / func_001D0828 of the same unit) that is tested through status(&res): the
 * struct lives at 0x4C0 (retail's dead 'sw a0, 0x4C0(sp)' and the 0x500 frame) and the test
 * reads the call value in v0 while the copy in a0 is kept for the return.
 */
typedef int s32;
struct Elem { char p[0x178]; };
extern char D_00688280[];
extern "C" void func_0043A408(void *, s32);
extern "C" void *func_0043DC20(void *);
extern "C" void func_00444210(void *, int);
struct Obj {
    void *vt; int pad; Elem arr[3]; char tail[0x50];
    ~Obj() {
        vt = D_00688280;
        if (arr != 0) {
            Elem *e = arr + 3;
            if (arr != e) {
                do { e--; func_00444210(e, 2); } while (arr != e);
            }
        }
        func_0043A408(this, 0);
    }
};
extern "C" s32 func_00435768(void *, s32);
extern "C" s32 func_004354F8(void *, s32);
struct Result { int value; };
static inline int status(const Result *const x) { return x->value; }
extern "C" Result func_001CEEC0(void *, void *, void *, Obj *, s32);
extern "C" void func_00435388(void *, s32, Obj *);

extern "C" s32 func_001CED68(void *a, void *b, void *c, s32 idx) {
    if (idx >= 0) {
        if (!func_00435768(c, idx) || func_004354F8(c, idx)) return 0;
    }
    Obj o;
    func_0043DC20(&o);
    Result res = func_001CEEC0(a, b, c, &o, idx);
    if (status(&res)) return res.value;
    if (idx >= 0) func_00435388(c, idx, &o);
    return 0;
}

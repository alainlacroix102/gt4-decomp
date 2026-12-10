/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 11 of 380 instructions differ. Not part of the build. */
/* Residue: one loop exit comes out bnez where retail has bnel with an annulled lw slot; the four constants hoisted
 * before the last loop load in a different order (zero first); two lwc1 pairs (out.f4 vs table entry) swapped.
 * The unused 12-byte `tmp` local gives the frame its store-free 16-byte hole at sp+0 (the documented `spare[4]`
 * idiom in knowledge/gt4.md); without it every stack offset moves by 0x10. throw() on the callees changed nothing. */
struct VEntry { short delta, index; void *(*fn)(void *); };
struct VObj { char pad[8]; VEntry *vtbl; };
struct Item { char pad[0x2880]; VObj *obj; };
struct List { char pad[8]; Item **items; };
struct World { char pad[0x60]; List *list; };
struct Owner { World *world; };
struct Res { char pad[0x50]; char *p50; };
struct Arg3 { int f0; int f4; };
struct Out { int f0; float f4; float f8; int fC; int f10; int f14; };
struct Info { int f0; int f4; int f8; };
struct Channel { float f0; float a, b, c, d; float e; char pad[0x178 - 0x18]; };
struct Group { Channel ch[6]; char pad[0x8D0 - 6 * 0x178]; };
struct Blk { char pad0[0xC]; float x; char pad10[4]; float z; char pad18[0xA0 - 0x18]; };
struct Seq { int id; char pad[0xAA0]; };
struct Range { float start[4], end[4], inv[4]; };
struct Pitmen {
    Info *info;
    char pad4[0x3E4 - 4];
    Group groups[6];
    char padx[0x789C - 0x3E4 - 6 * 0x8D0];
    Blk blk[6];
    char sub[0x9290 - 0x7C5C];
    int flags[6];
    char pad92A8[0x94C0 - 0x92A8];
    Range ranges[2];
    float on[6][4];
    float off[6][4];
    char pad95E0[0x9658 - 0x95E0];
    int modes[6];
    char pad9670[0x9684 - 0x9670];
    int kinds[6];
    int kinds2[6];
};
extern char D_006A3058[];
extern float D_006A3060[];
extern char D_006A3070[];
extern float D_006A3078[];
extern "C" void func_003CF198(Pitmen *);
extern "C" int func_003CC7B0(Pitmen *);
extern "C" int func_0034C750(Owner *);
extern "C" void func_003CCAE0(Pitmen *);
extern "C" void func_003CCA38(Pitmen *);
extern "C" void *func_0034C190(Owner *, int);
extern "C" void *func_00396800(int, List *);
extern "C" void func_003CB070(Blk *, int, Owner *, void *);
extern "C" void func_003CD730(Pitmen *, int, void *);
extern "C" void func_003CDB20(Pitmen *, int, Owner *);
extern "C" void func_003CE178(Pitmen *, int, void *);
extern "C" int func_003CE288(Pitmen *, int, Owner *, int *, int *);
extern "C" void func_003CE930(Pitmen *, int, Owner *);
extern "C" void Pitmen__initCamera(Pitmen *, int, void *, float, int, int, int);
extern "C" float func_003F3738(void *);
extern "C" float func_003F3708(void *);
extern "C" int func_003C9F38(void *);
extern "C" void func_003CD430(Pitmen *, int, Owner *);
extern "C" int func_003CC8E8(Pitmen *);
extern "C" void func_003D5528(char *, int, int, Pitmen *);
extern "C" void func_003D55C0(char *, int, int, void *, int);
extern "C" void func_003CCC28(Pitmen *, int, Owner *, Arg3 *);
extern "C" void func_003CD920(Pitmen *, Owner *);
extern "C" void *func_003CC808(Pitmen *);
extern "C" int func_00429F98(Out *, void *, int, const char *);

inline void set(Channel *c, float a, float b, float cc, float d) { c->a = a; c->d = d; c->b = b; c->c = cc; }
inline void clear(Out *o, float z) { o->f0 = 0; o->f4 = z; o->f8 = z; o->fC = 0; o->f10 = 0; o->f14 = 0; }

extern "C" void func_003CEB90(Pitmen *self, int unused, Owner *owner, Arg3 *arg)
{
    func_003CF198(self);
    if (!func_003CC7B0(self)) return;
    if (!func_0034C750(owner)) return;
    func_003CCAE0(self);
    func_003CCA38(self);
    int n = *(int *)((char *)owner + 0xF8A0);
    int cnt;
    int i;
    struct { float x, y, z; } tmp;
    int f1, f2;
    for (i = 0; i < n; i++) {
        void *car = func_0034C190(owner, i);
        List *list = owner->world->list;
        Group *g = &self->groups[i];
        Item *item = list->items[i];
        func_003CB070(&self->blk[i], i, owner, func_00396800(arg->f4, list));
        func_003CD730(self, i, car);
        func_003CDB20(self, i, owner);
        func_003CE178(self, i, car);
        f1 = 1;
        f2 = 1;
        if (func_003CE288(self, i, owner, &f1, &f2)) {
            VObj *o = item->obj;
            VEntry *e = &o->vtbl[10];
            Res *r = (Res *)e->fn((char *)o + e->delta);
            float side = 0.0f;
            if (r->p50) side = *(float *)(r->p50 + 0xB4);
            func_003CE930(self, i, owner);
            Pitmen__initCamera(self, i, car, side, self->modes[i], f1, f2);
        } else {
            func_003CE930(self, i, owner);
            Pitmen__initCamera(self, i, car, 0.0f, 0, f1, f2);
        }
        float w = func_003F3738(car) * 0.5f;
        if (w < 0x1.b53f7cp+0f) w = 0x1.b53f7cp+0f;
        if (self->info->f8 == 0) w = -w;
        set(&g->ch[5], w, 0.0f, -1.0f - func_003F3708(car), 0.0f);
        cnt = 4;
        int k = func_003C9F38(car);
        self->kinds2[i] = k;
        self->kinds[i] = k;
        func_003CD430(self, i, owner);
        if (self->kinds[i]) self->flags[i] = 1; else self->flags[i] = 0;
        int j = 0;
        do {
            if (self->kinds[i] < 4) {
                self->on[i][j] = 1.0f;
                self->off[i][j] = 0.0f;
            } else {
                self->on[i][j] = 0.0f;
                self->off[i][j] = 1.0f;
            }
            j++;
        } while (--cnt);
    }
    int f8 = self->info->f8;
    char *sub = self->sub;
    func_003D5528(sub, f8, func_003CC8E8(self), self);
    for (i = 0; i < n; i++) {
        int lvl = 0;
        if (i > 0) {
            const char *m = (const char *)self + i * 0xA0;
            float dx = *(const float *)(m + 0x78A8) - *(const float *)(m + 0x7808);
            float dz = *(const float *)(m + 0x78B0) - *(const float *)(m + 0x7810);
            float d = dx * dx + dz * dz;
            if (d <= 225.0f) lvl = 2;
            else if (d <= 625.0f) lvl = 1;
        }
        func_003D55C0(sub, i, self->kinds[i], func_0034C190(owner, i), lvl);
    }
    for (i = 0; i < n; i++) {
        func_003CCC28(self, i, owner, arg);
    }
    func_003CD920(self, owner);
    Seq *seqs = (Seq *)((char *)self + 0x38C4);
    float d = 0x1.555554p-3f;
    for (cnt = 0; cnt < 4; cnt++) {
        Out out;
        clear(&out, 0.0f);
        if (func_00429F98(&out, func_003CC808(self), seqs[cnt].id, D_006A3058)) {
            float a = out.f4 + D_006A3060[cnt];
            float b = a + d;
            self->ranges[0].start[cnt] = a;
            self->ranges[0].end[cnt] = b;
            self->ranges[0].inv[cnt] = 1.0f / (b - a);
        } else {
            self->ranges[0].start[cnt] = -1.0f;
            self->ranges[0].end[cnt] = -1.0f;
            self->ranges[0].inv[cnt] = 1.0f;
        }
        if (func_00429F98(&out, func_003CC808(self), seqs[cnt].id, D_006A3070)) {
            float a = out.f4 + D_006A3078[cnt];
            float b = a + d;
            float *p = &self->ranges[1].start[cnt];
            p[0] = a;
            p[4] = b;
            p[8] = 1.0f / (b - a);
        } else {
            self->ranges[1].start[cnt] = -1.0f;
            self->ranges[1].end[cnt] = -1.0f;
            self->ranges[1].inv[cnt] = 1.0f;
        }
    }
}

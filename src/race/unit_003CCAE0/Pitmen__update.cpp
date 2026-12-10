/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Pitmen::update(team, dc, dt): per-team pit-crew update; six crew members, motion playback, wheel weights, sounds.
 * Match notes: arrays are indexed straight off the loop counter (time/motion/weights/x/y become loop givs);
 * the range table is a Range struct array; callees func_003CC960/is_tireman/func_003CF938 are throw() so reorg
 * fills the branch slots from the fall-through; func_00429360 takes (t, w, out*) so its register args order as
 * retail; fmaxs/fmins are statement-expression macros so the 0.01 constant is hoisted in the second loop pass;
 * `on` (=1) is a spilled pseudo whose reloads give retail's reload-register rotation; the first 0x9260 store
 * indexes with ofs/sizeof so combine (not gcse) folds it onto the spilled team*4. */
#include "types.h"

#define fmaxs(a, b) ({ f32 r_; __asm__("max.s %0, %1, %2" : "=f"(r_) : "f"(a), "f"(b)); r_; })
#define fmins(a, b) ({ f32 r_; __asm__("min.s %0, %1, %2" : "=f"(r_) : "f"(a), "f"(b)); r_; })

struct ElemInfo { union { const char *name; f32 time; }; f32 start; f32 end; s32 a; s32 loop; s32 state; };
struct MotionSetPlayer { s32 a, b, c, d; };

extern char D_006A3098[];
extern char D_006A30A0[];
extern char D_006A30B0[];
extern char D_006A30C0[];
extern char D_006A30D0[];
extern char D_006A30E0[];
extern char D_006A30F0[];

extern "C" s32 func_0034C190(void *);
extern "C" void func_0040C130(void *, s32, s32, f32, f32);
extern "C" s32 func_0035BD10(s32, u8 *, u8 *, u8 *);
extern "C" void func_003D3278(char *, s32);
extern "C" void func_003D32B0(char *, s32);
extern "C" void func_003D32E8(char *, s32);
extern "C" void func_003D3320(char *, s32);
extern "C" void func_003D5610(void *, s32, void *, s32, f32);
extern "C" s32 func_003CF5C8(char *, s32, s32, s32, s32);
extern "C" s32 Pitmen__is_tireman(s32) throw();
extern "C" s32 func_003CC960(s32) throw();
extern "C" void func_003CF868(char *, s32, s32, s32, f32 *, s32 *, s32);
extern "C" s32 func_0035BEB0(s32);
extern "C" void func_003CB028(f32 *);
extern "C" s32 Pitmen__getMotion(char *);
extern "C" void GT4_Motion__MotionSetPlayer__getPlayListElementInformation(ElemInfo *, s32, s32, f32);
extern "C" s32 func_0057F238(const char *, const char *);
extern "C" f32 func_003447F8(s32, f32);
extern "C" void func_00427800(ElemInfo *, s32, f32, f32);
extern "C" void func_00429BC0(s32, ElemInfo *);
extern "C" void func_00427820(MotionSetPlayer *);
extern "C" void GT4_Motion__MotionSetPlayer__set(MotionSetPlayer *, s32, s32);
extern "C" s32 func_00429360(MotionSetPlayer *, s32, const char *, f32, f32, f32 *);
extern "C" f32 func_00429740(MotionSetPlayer *, s32, const char *, f32, f32, f32);
extern "C" void func_003CF938(char *, s32, s32, f32, f32, f32) throw();
extern "C" void func_00393428(s32, s32, f32, f32);
extern "C" s32 func_0035BE38(s32);


struct T {
    char p0[0x50];
    s32 f50[4];
    s32 f60[4];
    char p1[0x9270 - 0x70];
    s32 f9270[4];
    char p2[0x9680 - 0x9280];
    s32 modes[4];
    char p3[0x96D0 - 0x9690];
    s32 x[24][2];
    s32 y[24][2];
    char p4[0x98B0 - 0x9850];
    s32 pair[4][2];
};

struct Channel { f32 time; char pad[0x178 - 4]; };
struct Group { Channel ch[6]; char pad[0x8D0 - 6 * 0x178]; };
struct Seq { s32 id; char pad[0xAA0]; };
struct PG { char pad[0x3E4]; Group g[4]; };
struct PM { char pad[0x38C4]; Seq s[6]; };
struct PW { char pad[0x9140]; f32 wb[4][4]; char p1[0x9520 - 0x9180]; f32 on[4][4]; char p2[0x9580 - 0x9560]; f32 off[4][4]; };
struct Range { f32 start[4], end[4], inv[4]; };
struct PR { char pad[0x94C0]; Range r[2]; };
#define I32(o) (*(s32 *)(self + (o)))
#define F32(o) (*(f32 *)(self + (o)))

static inline void getInfo(ElemInfo *p, s32 m, s32 id, f32 t) { GT4_Motion__MotionSetPlayer__getPlayListElementInformation(p, m, id, t); }
static inline int busy(f32 *t)
{
    return ((s32 *)t)[0x170 / 4] != 0 || ((s32 *)t)[0x174 / 4] != 0;
}

inline float scaleValue(const char *self, int variant) { int offset = variant * 0xA0; const char *base = self; const char *metric = base + offset; return *(const float *)(metric + 0x78AC); }
extern "C" void Pitmen__update(char *self, s32 team, void *dc, f32 dt)
{
    s32 one = 1;
    s32 r = 0;
    T *a = (T *)(self + 4);
    s32 h = func_0034C190(dc);
    s32 status = a->modes[team];
    u32 ofs = team * sizeof(s32);
    func_0040C130(self + team * 0x30 + 0x2C4, h, (u32)(status - 2) < 3, dt, scaleValue(self, team));
    if (status == one) {
        u8 f[3];
        r = func_0035BD10(h, &f[0], &f[1], &f[2]);
        switch (r) {
        case 1:
            func_003D3278(self, team);
            func_003D32B0(self, team);
            func_003D32E8(self, team);
            func_003D3320(self, team);
            a->f50[team] = status;
            break;
        case 3:
            { T *c = (T *)(self + 0xC); c->f60[team] = status; }
        case 2:
            if (f[0] == 0) func_003D3278(self, team);
            if (f[1] == 0) func_003D32B0(self, team);
            if (f[2] == 0) func_003D32E8(self, team);
            break;
        }
    }
    T *c = (T *)(self + 0xC);
    if (I32(0x9680) != 0) {
        func_003D5610(self + 0x7C5C, team, dc, r, dt);
    }
    c->pair[team][0] = ((T *)(self + 8))->pair[team][0];
    ((T *)(self + 8))->pair[team][0] = 0;
    T *b = (T *)(self + 8);
    s32 prev = b->f9270[team];
    s32 on = 1;
    for (s32 i = 0; i < 6; i++) {
        s32 ok = 1;
        ElemInfo info;
        s32 state = func_003CF5C8(self, i, h, status, team);
        f32 *time = &((PG *)self)->g[team].ch[i].time;
        s32 *motion = &((PM *)self)->s[i].id;
        if (Pitmen__is_tireman(i)) {
            func_003CF868(self, state, i, team, time, motion, h);
        }
        if (func_003CC960(i) && func_0035BEB0(h) == 1) {
            ((s32 *)(self + 0x9260))[ofs / sizeof(s32)] = 1;
        }
        if (state < 0) {
            ((s32 *)(self + 0x9260))[team] = 0;
            b->f9270[team] = 0;
            *time = 0.0f;
            ((s32 *)time)[0x16C / 4] = 0;
            func_003CB028(time);
            if (Pitmen__is_tireman(i)) {
                b->x[team * 4 + i][0] = 0;
                b->x[team * 4 + i][1] = 0;
                b->y[team * 4 + i][0] = 0;
                b->y[team * 4 + i][1] = 0;
            }
            continue;
        }
        if (func_003CC960(i)) {
            s32 v = 0;
            s32 x = state ^ 1;
            if (x == 0) v = state;
            b->f9270[team] = v;
            info.name = 0;
            info.end = info.start = 0.0f;
            info.a = 0;
            info.loop = 0;
            info.state = 0;
            getInfo(&info, Pitmen__getMotion(self), *motion, *time);
            if (info.name != 0 && func_0057F238(info.name, D_006A3098) == 0) {
                f32 k = fmins(fmaxs((func_003447F8(h, 0.0f) + F32(team * 4 + 0x9640) - 0x1.395810p-1f) / 0x1.28f5c0p-2f, 0x1.47ae14p-7f), 0x1.fae146p-1f);
                if (state < 2) {
                    if (info.start + (info.end - info.start) * k < *time) {
                        ok = 0;
                        if (team == I32(0x9678)) {
                            *(s32 *)((char *)b + team * 8 + 0x98B0) = on;
                        }
                    }
                } else {
                    f32 t = *time;
                    *time = t + (info.end - t) * 2.0f - dt;
                }
            }
        }
        if (Pitmen__is_tireman(i)) {
            f32 t = *time;
            if (t < ((PR *)self)->r[0].start[i]) {
                ((PW *)self)->on[team][i] = 1.0f;
                ((PW *)self)->off[team][i] = 0.0f;
            } else if (t < ((PR *)self)->r[0].end[i]) {
                ((PW *)self)->on[team][i] = (((PR *)self)->r[0].end[i] - t) * ((PR *)self)->r[0].inv[i];
                ((PW *)self)->off[team][i] = 0.0f;
            } else if (t < ((PR *)self)->r[1].start[i]) {
                ((PW *)self)->on[team][i] = 0.0f;
                ((PW *)self)->off[team][i] = 0.0f;
            } else if (t < ((PR *)self)->r[1].end[i]) {
                ((PW *)self)->on[team][i] = 0.0f;
                ((PW *)self)->off[team][i] = 1.0f - (((PR *)self)->r[1].end[i] - *time) * ((PR *)self)->r[1].inv[i];
            } else {
                ((PW *)self)->on[team][i] = 0.0f;
                ((PW *)self)->off[team][i] = 1.0f;
            }
        }
        if (ok && !busy(time)) {
            f32 t0 = *time;
            f32 t1;
            func_00427800(&info, *motion, t0, dt);
            info.state = state;
            info.loop = on;
            func_00429BC0(Pitmen__getMotion(self), &info);
            t1 = info.time;
            *time = t1;
            MotionSetPlayer player;
            func_00427820(&player);
            GT4_Motion__MotionSetPlayer__set(&player, 0, Pitmen__getMotion(self));
            if (Pitmen__is_tireman(i)) {
                f32 fx = 0.0f;
                f32 fy = 0.0f;
                f32 v;
                if (func_00429360(&player, *motion, D_006A30A0, t1, ((PW *)self)->wb[team][i], &v)) {
                    if (__builtin_fabsf(v) > 0x1.47ae14p-7f) fx = v + fx;
                }
                if (func_00429360(&player, *motion, D_006A30B0, t1, ((PW *)self)->wb[team][i], &v)) {
                    if (__builtin_fabsf(v) > 0x1.47ae14p-7f) fy += v;
                }
                func_003CF938(self, team, i, dt, fx, fy);
            }
            if (team == I32(0x9678)) {
                f32 a = func_00429740(&player, *motion, D_006A30C0, t0, t1, dt);
                f32 b = func_00429740(&player, *motion, D_006A30D0, t0, t1, dt);
                f32 c = func_00429740(&player, *motion, D_006A30E0, t0, t1, dt);
                f32 d = func_00429740(&player, *motion, D_006A30F0, t0, t1, dt);
                if (a > 0.0f) func_00393428(0x43, 0x40, 1.0f, 1.0f);
                if (b > 0.0f) func_00393428(0x3F, 0x40, 1.0f, 1.0f);
                if (c > 0.0f) func_00393428(0x40, 0x40, 1.0f, 1.0f);
                if (d > 0.0f) func_00393428(0x42, 0x40, 1.0f, 1.0f);
            }
        }
        if (!busy(time) && team == I32(0x9678)) {
            if (func_003CC960(i) && prev != b->f9270[team]) {
                func_00393428(0x45, 0x40, 1.0f, 1.0f);
            }
        }
    }
    if (team == I32(0x9678) && func_0035BE38(h)) {
        func_00393428(0x41, 0x40, 1.0f, 1.0f);
    }
}

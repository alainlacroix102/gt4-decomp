/* compiler: ee-gcc2.96-no-strict-aliasing */
/* RaceCourseSound::playUpdate: picks the nearest course sound sources for the cars through virtual calls, finds the
 * runway data at the car position (GT4Course::RunwayData::search), and updates the channel volumes, pans and the four
 * SePlayer::Play tails. res.a is written through a short pointer, which makes it an ordering barrier for sched1 and
 * gives the original's store order before the search call. */
struct VEntry { short delta; short index; void *fn; };
struct V3 { float x, y, z; };
struct V4 { float x, y, z, w; };

struct Car {
    char *vtbl;
    char pad4[0x9B4];
    int count;
};
struct Src { int active; struct { char pad[0x3C]; float level; } *data; };
struct Group { char pad[0x14]; Src *left; Src *right; };
struct Course { char pad[0x8C]; Group *group; };
struct Holder { char pad4[4]; Course *course; };
struct Mgr { char pad[0x64]; char *vtbl; };
struct Ctx { char pad[0x60]; int entry; char pad64[0x1C]; Holder *holder; Mgr *mgr; };
struct Rec { char pad[0x40]; };
struct Result { char pad[0x10]; unsigned flags; char pad14[0x18]; short a, b; float x, y, z; };
struct SePlayer { char pad[0x20]; int active; };
struct Self { int playing; SePlayer ch[5]; SePlayer rl, rr, fl, fr, brake; char pad16C[0]; float level; };

extern char SDDRV__VoiceSystem__master_[];
extern float RaceCarSound__external_volume_;

extern "C" void RaceCourseSound__playStop(Self *, int);
extern "C" void RaceCourseSound__playStart(Self *);
extern "C" void *CourseData__getRunway(Course *);
extern "C" void RaceEntryBase__sortByRank(int);
extern "C" void func_00457700(V3 *);
extern "C" void func_00372080(Car *, int);
extern "C" void func_00457F60(Group *, Rec *, Ctx *, V4 *, V4 *, V4 *);
extern "C" int GT4Course__RunwayData__search(void *, Result *, const float *);
extern "C" void func_00457738(V3 *, Rec *);
extern "C" void func_0055CD18(void *, int, int, int);
extern "C" float RaceCarSound__getMasterVolume(Src *);
extern "C" void SePlayer__Play(SePlayer *, float, float, int, int, float, int);

#define VCALL(obj, vt, off, T) VEntry *e = (VEntry *)((vt) + (off)); T e->fn
static inline float maxf(float a, float b) { float r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline float minf(float a, float b) { float r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline float clampf(float v, float lo, float hi) { return v < lo ? -1.0f : (hi < v ? 1.0f : v); }
static inline int imin(int a, int b) { return b < a ? b : a; }
static inline int toFixed1(float v) {
    if (v < 0.0f) v = -v;
    if (1.0f <= v) return 0x7FFFFFFE;
    return imin((int)(v * 2147483647.0f), 0x7FFFFFFE);
}
static inline int toFixed(float v, float one, int max) {
    if (v < 0.0f) v = -v;
    if (one <= v) return 0x7FFFFFFE;
    return imin((int)(v * 2147483647.0f), max);
}

static inline int vci(Car *o, int off) { VEntry *e = (VEntry *)(o->vtbl + off); return ((int (*)(void *))e->fn)((char *)o + e->delta); }
static inline void *vcp(Mgr *o, int off, int a) { VEntry *e = (VEntry *)(o->vtbl + off); return ((void *(*)(void *, int))e->fn)((char *)o + e->delta, a); }
static inline float *vcm(Car *o, int off) { VEntry *e = (VEntry *)(o->vtbl + off); return ((float *(*)(void *))e->fn)((char *)o + e->delta); }
static inline float vcf(Car *o, int off, float a) { VEntry *e = (VEntry *)(o->vtbl + off); return ((float (*)(void *, float))e->fn)((char *)o + e->delta, a); }
static inline float vcfi(Car *o, int off, int a) { VEntry *e = (VEntry *)(o->vtbl + off); return ((float (*)(void *, int))e->fn)((char *)o + e->delta, a); }

extern "C" void RaceCourseSound__playUpdate(Self *self, Ctx *ctx)
{
    Course *course = ctx->holder->course;
    Group *group = course->group;
    if (group == 0) return;
    Mgr *mgr = ctx->mgr;
    Car *car = (Car *)vcp(mgr, 0xD0, 0);
    if (vci(car, 0x100) == 0) {
        RaceCourseSound__playStop(self, 0);
        RaceCourseSound__playStart(self);
        return;
    }
    int mode = 0;
    int i;
    int count = car->count;
    void *runway = CourseData__getRunway(course);
    float rear = 0.0f;
    float front = rear;
    RaceEntryBase__sortByRank(ctx->entry);
    V3 pan[5];
    func_00457700(pan);
    for (i = 0; i < count; i++) {
        V4 pos, axis, vel;
        Rec rec;
        Result res;
        func_00372080(car, i);
        pos.x = vcf(car, 0x20, 0.0f);
        pos.y = vcf(car, 0x28, 0.0f);
        pos.z = vcf(car, 0x30, 0.0f);
        pos.w = 1.0f;
        float *m = vcm(car, 0xF8);
        axis.x = m[0];
        axis.y = m[4];
        axis.z = m[8];
        axis.w = 1.0f;
        if (vci(car, 0x100) != 0) {
            vel.x = pos.x - vcfi(car, 0xE0, 1);
            vel.y = pos.y - vcfi(car, 0xE8, 1);
            vel.z = pos.z - vcfi(car, 0xF0, 1);
            vel.w = 1.0f;
        } else {
            vel.x = 0.0f;
            vel.y = 0.0f;
            vel.z = 0.0f;
            vel.w = 1.0f;
        }
        func_00457F60(group, &rec, ctx, &pos, &axis, &vel);
        short *pa = &res.a;
        *pa = -1;
        res.x = pos.x;
        res.y = pos.y + 5.0f;
        res.z = pos.z;
        res.b = -1;
        int found = GT4Course__RunwayData__search(runway, &res, &pos.x);
        int kind = found ? res.flags : 0;
        switch (kind & 0x18) {
        case 0:
            break;
        case 0x18:
            mode = 1;
            break;
        case 8:
            rear = 1.0f;
            mode = 2;
            break;
        case 0x10:
            mode = 1;
            front = 1.0f;
            break;
        }
        func_00457738(pan, &rec);
    }
    if (count >= 2) mode = 0;
    float target;
    if (mode != 0) target = mode * 0.25f;
    else target = 0.125f;
    float cur = self->level;
    float d = target - cur;
    float step = 0.02777778f;
    if (d < 0.0f) d = maxf(d, -step);
    else d = minf(d, step);
    cur += d;
    self->level = cur;
    mode = (int)(cur * 32767.0f);
    func_0055CD18(SDDRV__VoiceSystem__master_, 2, mode, mode);
    if (group->left->active != 0) {
        float v = group->left->data->level;
        pan[0].z = 1.0f;
        pan[0].x = v;
        pan[0].y = v;
    }
    Src *right = group->right;
    if (right->active != 0) {
        float v = right->data->level;
        pan[1].z = 1.0f;
        pan[1].x = v;
        pan[1].y = v;
    }
    pan[4].z = 1.0f;
    pan[3].z = 1.0f;
    float one = 1.0f;
    float lo = -1.0f;
    int max = 0x7FFFFFFE;
    float gain = RaceCarSound__external_volume_ * RaceCarSound__getMasterVolume(right);
    SePlayer *ch = self->ch;
    V3 *p = pan;
    int *act = &self->ch[0].active;
    i = 4;
loop:
    if (*act != 0) {
        float l = clampf(p->x, lo, one) * gain;
        float r = clampf(p->y, lo, one) * gain;
        float mx = maxf(l, r);
        float pitch = p->z;
        if (count != 1) {
            r = mx;
            pitch = 1.0f;
            l = r;
        }
        SePlayer__Play(ch, l, r, toFixed(mx, one, max), 0, pitch, 0x40);
    }
    i--;
    ch++;
    p++;
    act += 9;
    if (i >= 0) goto loop;
    rear *= gain;
    front *= gain;
    int rv = toFixed1(rear);
    int fv = toFixed1(front);
    SePlayer__Play(&self->rl, rear, 0.0f, rv, 0, 1.0f, 0x40);
    SePlayer__Play(&self->rr, 0.0f, rear, rv, 0, 1.0f, 0x40);
    SePlayer__Play(&self->fl, 0.0f, front, fv, 0, 1.0f, 0x40);
    SePlayer__Play(&self->fr, front, 0.0f, fv, 0, 1.0f, 0x40);
    float brake = 0.0f;
    if (vci(car, 0x130) & 1) brake = 1.0f;
    SePlayer__Play(&self->brake, brake, brake, toFixed1(brake), 0, 1.0f, 0x40);
}

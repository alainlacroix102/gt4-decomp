/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 9 of 665 instructions differ. Not part of the build.
 *
 * Builds a scratchpad GS packet: the 0x150-byte register header (as in the matched sibling
 * func_004A9ED8, but the last quad is written with the end pointer taken inside its do/while, which
 * lets sched2 put `addiu a2,t4,0x150` after the last two `sd` as retail does), then texture/sprite
 * batches through func_004A8FB0..func_004A91B8 in two loops of eight, then the DMA tag, VIF words
 * and the parameter block at start + 0x10, and sets 0x3007DF07DF in the scratchpad flags. The tail
 * statement order was found by a greedy adjacent-swap search.
 * Left (9 rows, one window in the tail): retail loads the 0xFFF mask and stores `end[2] = 0` before
 * computing end + 4 and storing spr->cur, so its first scissor reload lands in v0; here end + 4 and
 * the spr->cur store come first and the reload goes to a0.
 */
#include "spr.h"
typedef unsigned int u32;
typedef unsigned long u64;
struct Quad { u32 w0; u32 w4; u64 reg; };
#define SET64(dst, val, addr) do { Quad *q = (dst); u64 data = (val); u64 reg = (addr); *(u64 *)q = data; q->reg = reg; } while (0)
/* the last quad: also yields the address just past it */
#define SET64_END(dst, val, addr, end) do { Quad *q = (dst); (end) = (char *)(q + 1); u64 data = (val); u64 reg = (addr); *(u64 *)q = data; q->reg = reg; } while (0)
typedef unsigned int u128 __attribute__((mode(TI)));

struct Packet {
    int f0;
    u128 *ptr;
    int count;
    int fC;
    int total;
};
struct AD { u64 data; u64 reg; };
struct Spr {
    char pad0[0x1D8];
    u64 flags;
    char pad1E0[0x18];
    char *cur;
};

#define SET_AD(p, d, r) do { u64 *a_ = (u64 *)(p); a_[0] = (d); a_[1] = (r); } while (0)

extern "C" void func_004A8FB0(Packet *, int);
extern "C" void func_004A9020(Packet *);
extern "C" void func_004A9060(Packet *, int);
extern "C" void func_004A90A8(Packet *, int, u64, int);
extern "C" void func_004A90F0(Packet *);
extern "C" int func_004A9108(Packet *, u64, u64);
extern "C" int func_004A9170(Packet *, u64, u64);
extern "C" int func_004A91B8(Packet *);

static inline void hdr(u32 fbp, int unused, u64 scissor2)
{
    Spr *s = (Spr *)spr_base();
    u32 *p = (u32 *)s->cur;
    p[0] = 0x10000014;
    p[1] = 0;
    p[2] = 0x06008000;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0x13000000;
    p[7] = 0x51000013;
    SET64((Quad *)(p + 8), 0x1000000000008012ULL, 0xE);
    SET64((Quad *)(p + 12), 0x0FFF00000FFF0000ULL, 0x40);
    SET64((Quad *)(p + 16), scissor2, 0x41);
    SET64((Quad *)(p + 20), (u64)(fbp & 0x1FF) | 0xFFFFFF00010000ULL, 0x4C);
    SET64((Quad *)(p + 24), 0x0000800000008000ULL, 0x18);
    SET64((Quad *)(p + 28), 0x3F8000000000ULL, 0x19);
    SET64((Quad *)(p + 32), 0x8000000068ULL, 0x42);
    SET64((Quad *)(p + 36), 1, 0x1A);
    SET64((Quad *)(p + 40), 0, 9);
    SET64((Quad *)(p + 44), 1, 0x14);
    SET64((Quad *)(p + 48), 1, 0x15);
    SET64((Quad *)(p + 52), 0x31002, 0x47);
    SET64((Quad *)(p + 56), 0x31002, 0x48);
    SET64((Quad *)(p + 60), 0x101000000ULL, 0x4E);
    SET64((Quad *)(p + 64), 0x101000000ULL, 0x4F);
    SET64((Quad *)(p + 68), 0, 0x49);
    SET64((Quad *)(p + 72), 0, 0x4A);
    SET64((Quad *)(p + 76), 0, 0x4B);
    char *end;
    SET64_END((Quad *)(p + 80), 0x80000000ULL, 1, end);
    s->cur = end;
}
extern "C" void func_004A9470(u32 fbp, u32 a, u32 b, u32 c, u32 buf, u32 p0, u32 p1, u64 scissor, int mode)
{
    Packet pkt;
    Spr *spr = (Spr *)spr_base();
    p1 >>= 6;
    p0 >>= 6;
    fbp >>= 6;
    a >>= 11;
    b >>= 11;
    c >>= 11;
    buf >>= 11;
    hdr(buf, 0, scissor);
    u32 *start = (u32 *)spr->cur;
    u32 *params = start + 4;
    func_004A8FB0(&pkt, (int)(start + 0x1C));
    u64 tex1 = ((u64)p0 << 37) | 0xA000000E40000000UL;
    u64 tex2 = (u64)p1 | 0xA000000D4D304000UL;
    func_004A9060(&pkt, 0x116);
    int r0 = func_004A9108(&pkt, 6, tex1);
    func_004A9108(&pkt, 8, 0);
    func_004A90A8(&pkt, 4, 0x53D3, 0x20);
    int i;
    for (i = 0; i < 8; i++) {
        u32 xy = ((i >> 2) << 24) | ((i & 3) << 8);
        u32 uv = i << 8;
        func_004A9170(&pkt, uv, xy + 0x80008000);
        func_004A9170(&pkt, uv + 0x04000080, xy + 0x81008080);
        func_004A9170(&pkt, uv + 0x00100000, xy + 0x80008080);
        func_004A9170(&pkt, uv + 0x04100080, xy + 0x81008100);
    }
    for (i = 0; i < 8; i++) {
        u32 xy = ((i >> 2) << 24) | ((i & 3) << 8);
        u32 uv = i << 8;
        func_004A9170(&pkt, uv + 0x80, xy + 0x82008000);
        func_004A9170(&pkt, uv + 0x04000100, xy + 0x83008080);
        func_004A9170(&pkt, uv + 0x00100080, xy + 0x82008080);
        func_004A9170(&pkt, uv + 0x04100100, xy + 0x83008100);
    }
    func_004A9020(&pkt);
    func_004A9108(&pkt, 8, 0x3F73);
    func_004A90A8(&pkt, 4, 0x53D3, 0x10);
    for (i = 0; i < 8; i++) {
        u32 xy = ((i >> 2) << 24) | ((i & 3) << 8);
        u32 uv = i << 8;
        func_004A9170(&pkt, uv + 0x00200040, xy + 0x84008000);
        func_004A9170(&pkt, uv + 0x042000C0, xy + 0x85008080);
        func_004A9170(&pkt, uv + 0x00300040, xy + 0x84008080);
        func_004A9170(&pkt, uv + 0x043000C0, xy + 0x85008100);
    }
    func_004A9060(&pkt, 0x316);
    int r1 = func_004A9108(&pkt, 0x4D, 0x00FFFFFF00000000UL);
    func_004A90A8(&pkt, 6, 0x53D3F7, 8);
    for (i = 0; i < 8; i++) {
        int idx = (i & 1) | ((i & 2) << 1) | ((i & 4) >> 1);
        func_004A9170(&pkt, tex2 | ((u64)((buf << 5) + idx * 4) << 37), 0);
        func_004A9170(&pkt, 0, 0x3F800000u + (i << 7));
        func_004A9170(&pkt, 0x02000080, 0x41800080u + (i << 7));
    }
    func_004A9060(&pkt, 0x316);
    int r2 = func_004A9108(&pkt, 0x4D, 0x00FFFFFF00000000UL);
    func_004A90A8(&pkt, 6, 0x53D3F7, 8);
    for (i = 0; i < 8; i++) {
        int idx = (i & 1) | ((i & 2) << 1) | ((i & 4) >> 1);
        func_004A9170(&pkt, tex2 | ((u64)(((buf + 1) << 5) + idx * 4) << 37), 0);
        func_004A9170(&pkt, 0, 0x3F800000u + (i << 7));
        func_004A9170(&pkt, 0x02000080, 0x41800080u + (i << 7));
    }
    func_004A9060(&pkt, 0x316);
    int r3 = func_004A9108(&pkt, 0x4D, 0x00FFFFFF00000000UL);
    func_004A90A8(&pkt, 6, 0x53D3F7, 8);
    for (i = 0; i < 8; i++) {
        int idx = (i & 1) | ((i & 2) << 1) | ((i & 4) >> 1);
        func_004A9170(&pkt, tex2 | ((u64)(((buf + 2) << 5) + idx * 4) << 37), 0);
        func_004A9170(&pkt, 0, 0x3F800000u + (i << 7));
        func_004A9170(&pkt, 0x02000080, 0x41800080u + (i << 7));
    }
    func_004A90F0(&pkt);
    u32 *end = (u32 *)func_004A91B8(&pkt);
    int size = (char *)end - (char *)start;
    spr->cur = (char *)end;
    end[0] = 0x150007D4;
    end[1] = 0x11000000;
    end[3] = 0x06000000;
    spr->cur = (char *)(end + 4);
    end[2] = 0;
    start[1] = 0;
    start[2] = 0;
    start[0] = (size / 16) | 0x10000000;
    u64 y0 = (scissor >> 32) & 0xFFF;
    u64 x1 = (scissor >> 16) & 0xFFF;
    u64 x0 = scissor & 0xFFF;
    u64 y1 = (scissor >> 48) & 0xFFF;
    int n = (int)((x1 >> 6) - (x0 >> 6) + 1) * (int)((y1 >> 5) - (y0 >> 5) + 1);
    start[3] = ((pkt.fC + pkt.total + 6) << 16) | 0x6C00C000;
    params[0] = 6;
    params[1] = pkt.fC + 6;
    params[2] = (pkt.total + 1) / 2;
    params[10] = n - 1;
    params[3] = n & 1;
    params[8] = fbp | 0xA9308000;
    params[9] = 0xA0000000;
    params[12] = a | 0x40000000;
    params[16] = b | 0x40000000;
    params[20] = c | 0x40000000;
    params[13] = 0x34800000;
    params[17] = 0x34800000;
    params[21] = 0x34800000;
    params[4] = r0;
    params[5] = r1;
    params[6] = r3;
    params[7] = r2;
    spr->flags |= 0x0000003007DF07DFUL;
}

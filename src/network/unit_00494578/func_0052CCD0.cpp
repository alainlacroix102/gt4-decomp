/* compiler: ee-gcc2.96-as2004 */
/* Network session lookup: checks whether a received packet's sequence number was already seen,
 * against the session's expected counter and then the queued packets (func_0052DD60 returns the
 * queue head). func_00528770 is declared throw(): without it reorg emits beql/bgezl where retail
 * has plain beqz/bgez. The queue walk uses its own pointer, not the session parameter. */
typedef unsigned char u8;
typedef unsigned short u16;

typedef union { u8 b[2]; u16 h; } Word;
typedef struct Queue { char pad[8]; unsigned limit; unsigned used; } Queue;
typedef struct Obj {
    int used;
    struct Obj *next;
    u8 data[0x24];
    Queue queue;
    char pad3C[0x76 - 0x3C];
    u16 remote;
    u16 expected;
} Obj;

extern "C" u16 func_00528770(u8 *) throw();
extern "C" Obj *func_0052DD60(Queue *);

extern "C" int func_0052CCD0(Obj *s, u8 *p, int *found) {
    struct { Word a, b; } w;
    u16 seq, e;

    *found = 0;
    if (s == 0) return 2;
    w.a.b[0] = p[0]; w.a.b[1] = p[1];
    w.a.h &= 0xf800;
    if (s->used) {
        if (w.a.h & 0x4000) {
            seq = func_00528770(p);
            if (s->expected >= 0x7fff) {
                if (s->expected - 0x7fff < seq && seq <= s->expected) {
                    *found = 1;
                    return 0;
                }
            } else if (seq <= s->expected || s->expected + 0x7fff < seq) {
                *found = 1;
                return 0;
            }
            Obj *o;
            for (o = func_0052DD60(&s->queue); o; o = o->next) {
                if (o->used) {
                    u8 *q = o->data;
                    w.b.b[0] = q[0]; w.b.b[1] = q[1];
                    w.b.h &= 0xf800;
                    if ((w.a.h & 0x4000) && (w.b.h & 0x4000) && seq == func_00528770(q)) {
                        *found = 1;
                        break;
                    }
                }
            }
        } else if (w.a.h & 0x2000) {
            if ((short)(s->remote - func_00528770(p)) >= 0) {
                *found = 1;
                if (s->remote < 0x7fff && (short)func_00528770(p) < 0) {
                    s->remote = func_00528770(p);
                    *found = 0;
                }
            }
        }
    }
    return 0;
}

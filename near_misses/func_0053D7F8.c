/* compiler: ee-gcc2.96-as2004g */
/* NOT MATCHING: 14 of 142 instructions differ. Not part of the build. */
/* State 10 of the session dispatcher func_0053EFD0: receives a 6-byte reply, checks its key and tag; on a
 * match stores the peer IP and byte-swapped port, clears the result, restarts the timer and runs the
 * owner's completion callback; otherwise re-sends every 800 ticks up to 5 times, then fails with 0xD6D9.
 * Written in C (as sibling func_0053ECE8); state/result are enum fields and the timer calls return int.
 * Remaining: frame offsets only. The original has a 16-byte stack record zeroed on entry whose port field
 * is written before self->port; declaring such a record (port pre-zeroed, then overwritten) matches exactly,
 * but the record exists only to place the port in that slot, so it is not used here. */
struct Pair { int lo, hi; };
struct Addr { int ip; unsigned short port; char pad[10]; };
struct Req { char x0; char x1; signed char kind; char rest[0xD]; };
struct Self;
enum Result { RESULT_OK };
enum State { STATE_IDLE };
struct Box { char pad[0x2074]; void (*cb)(struct Self *, int, struct Pair, int); };
struct Self {
    void *handle; char pad4[8]; struct Pair peer; int x14; int port; struct Pair key; int a2; enum Result x28; char t2c[8];
    unsigned int count; int connected; enum State state; char pad40[4]; struct Box *box;
};
struct Api {
    char pad0[0x20]; int (*send)(void *, struct Pair, int, struct Req *, int, int *);
    char pad24[0x10]; int (*recv)(void *, struct Pair *, int *, struct Addr *, int, int *);
    char pad38[0x3C]; int (*equal)(struct Pair, struct Pair);
};
extern struct Api *D_0064B4B0;
void func_0053EFA0(struct Self *);
int func_0053A878(void *);
int func_0053A890(void *, unsigned int *);

static inline void swap16(unsigned short *dst, unsigned short src)
{
    *dst = (unsigned short)((src << 8) | (src >> 8));
}

static inline void notify(struct Self *self)
{
    self->state = 0;
    self->box->cb(self, self->x28, self->peer, self->port);
    func_0053EFA0(self);
}

int func_0053D7F8(struct Self *self)
{
    struct Addr from;
    struct Pair key;
    unsigned short port;
    struct Req req;
    int a2;
    int got;
    unsigned int elapsed;
    int sent;
    int rc = 0;
    int r;

    got = 0;
    port = 0;
    if (D_0064B4B0->recv(self->handle, &key, &a2, &from, 6, &got) == 0 && got == 6) {
        if (D_0064B4B0->equal(self->key, key) != 0 && a2 == self->a2) {
            swap16(&port, from.port);
            self->peer.lo = from.ip;
            self->connected = 1;
            self->x28 = 0;
            self->port = port;
            func_0053A878(self->t2c);
            notify(self);
        } else {
            rc = 0xD6DF;
        }
    }
    if (self->state != 0) {
        func_0053A890(self->t2c, &elapsed);
        if (elapsed > 800) {
            if (self->count < 5) {
                sent = 0;
                req.kind = -28;
                r = D_0064B4B0->send(self->handle, self->key, self->a2, &req, 4, &sent);
                if (r == 0 && sent == 4) {
                    func_0053A878(self->t2c);
                    self->count++;
                } else {
                    self->x28 = r;
                    notify(self);
                }
            } else {
                self->x28 = 0xD6D9;
                notify(self);
            }
        }
    }
    return rc;
}

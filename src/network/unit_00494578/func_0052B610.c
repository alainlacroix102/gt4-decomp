/* compiler: ee-gcc2.96-nosched1 */
/* Drains a connection's receive queue: repeatedly calls the network API's recv callback (D_0064B4B0->recv)
 * into a 0x5AA-byte buffer and hands each packet of two or more bytes to func_0052B6A0, stopping when a
 * successful recv returns no data. Always returns 0. Built with the nosched1 profile (strict aliasing, first
 * scheduling pass off); reading the API pointer into a local before clearing count gives the original order. */
typedef struct Id { int a, b; } Id;
typedef struct Api { char pad[0x34]; int (*recv)(int, Id *, int *, int, int, unsigned int *); } Api;
typedef struct Conn { int handle; char pad[0x48]; int x4C; } Conn;
extern Api *D_0064B4B0;
extern void func_0052B6A0(Conn *, Id, int, unsigned int);
int func_0052B610(Conn *c)
{
    Id key;
    int len;
    unsigned int count = 0;
    do {
        Api *api = D_0064B4B0;
        count = 0;
        if (api->recv(c->handle, &key, &len, c->x4C, 0x5AA, &count) == 0) {
            if (count == 0) break;
            if (count >= 2) func_0052B6A0(c, key, len, count);
        }
    } while (count != 0);
    return 0;
}

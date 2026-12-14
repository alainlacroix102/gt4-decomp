// NOT MATCHING: 49 of 85 instructions differ. Not part of the build.
// Remaining: the reliable-flag conversion. The original tests delivery == 0 separately even though it
// gives the same result as the default (li 1; xor; sltu). A switch with case 0 and default as two arms
// that both set reliable = 1 matches exactly; it is not used because those arms duplicate each other.
/* Opens a transport connection for a node: fills a request with the caller's
   parameters, the global timeout and the node's event callbacks, then asks the
   transport layer to open it into node->handle. Returns 0 if the node is already
   open or the open succeeds; on failure closes the handle and returns 0x25. */
struct Node;
enum Delivery { DELIVERY_DEFAULT, DELIVERY_UNRELIABLE, DELIVERY_RELIABLE };
struct Request {
    int port, addr, timeout, mode, size, reliable, limit;
    void (*onError)(int, Node *);
    void (*onClose)(unsigned short, Node *);
    void (*onRecv)(int, unsigned, Node *);
    void (*onSent)(int, int, int, void *);
    void (*onState)(int, Node *);
    Node *user;
};
struct Node { char pad[0x164]; void *handle; };
struct Transport {
    int (*open)(Request *, void **);
    void (*close)(void *);
};
extern Transport *D_0064B4B8;
extern int D_0064B4F8;
extern "C" void func_005366B8(int, Node *);
extern "C" void func_00536758(unsigned short, Node *);
extern "C" void func_005368F8(int, unsigned, Node *);
extern "C" void func_00536A78(int, int, int, void *);
extern "C" void func_00536C40(int, Node *);
extern "C" void *func_005A48D8(void *, int, unsigned);

extern "C" int func_00532EA0(Node *node, int port, int addr, int mode, int size, int delivery, int limit)
{
    Request req;
    int reliable;

    if (node->handle == 0) {
        switch (delivery) {
        case DELIVERY_UNRELIABLE:
            reliable = 0;
            break;
        case DELIVERY_DEFAULT:
        default:
            reliable = 1;
            break;
        }
        func_005A48D8(&req, 0, sizeof(req));
        req.port = port;
        req.addr = addr;
        req.timeout = D_0064B4F8;
        req.mode = mode;
        req.size = size;
        req.reliable = reliable;
        req.limit = limit;
        req.onError = func_005366B8;
        req.onClose = func_00536758;
        req.onRecv = func_005368F8;
        req.onSent = func_00536A78;
        req.onState = func_00536C40;
        req.user = node;
        if (D_0064B4B8->open(&req, &node->handle) != 0) {
            D_0064B4B8->close(node->handle);
            node->handle = 0;
            return 0x25;
        }
    }
    return 0;
}

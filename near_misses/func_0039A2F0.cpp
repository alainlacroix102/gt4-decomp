// NOT MATCHING: 37 of 97 instructions differ. Not part of the build.
// Remaining: the draw call's coordinates. The original holds 0.0 in $f20 across the colour and
// texture-height calls and loads/converts tex->w before func_00105918. Naming the four texture
// coordinates as locals (float u0 = 0.0f, v0 = 0.0f, u1 = tex->w, v1 = func_00105918(tex)) after
// the colour call matches exactly; without u0/v0 it is 36 of 98. Those locals are each used once and
// only decide register and evaluation order, so they are not used here.
// Draws one screen region of a split view: locks the object's own GS buffer, sets the
// scissor to region i, enables or disables blending depending on alpha, sets the colour and
// draws the whole of the source texture into the region.
struct Rect { int x, y, w, h; };
struct GSBuffer { int a[4]; int x, y, w, h; int b[7]; };
struct SplitView { char pad[0x2c]; GSBuffer buf; int n; Rect r[5]; };
extern "C" void func_00105728(GSBuffer *);
extern "C" int func_00105918(GSBuffer *);
extern "C" void func_004A4550(int, int);
extern "C" void func_004A4810(int, int, int);
extern "C" void func_004AB040(int);
extern "C" void func_004A1638(int);
extern "C" void func_004AA1D8(float, float, float, float);
extern "C" void func_004A6788(float, float, float, float, float, float, float, float);

extern "C" void func_0039A2F0(SplitView *o, GSBuffer *tex, int i, float a, float r, float g, float b)
{
    if (i > o->n) return;
    func_00105728(&o->buf);
    int x = o->r[i].x;
    int y = o->r[i].y;
    int w = o->r[i].w;
    int h = o->r[i].h;
    func_004A4550(4, 2);
    func_004A4550(5, 2);
    func_004A4810(0, x, x + w - 1);
    func_004A4810(1, y, y + h - 1);
    if (a == 1.0f) func_004AB040(6);
    else func_004A1638(6);
    func_004AA1D8(r, g, b, a);
    func_004A6788(0.0f, 0.0f, (float)tex->w, (float)func_00105918(tex), (float)x, (float)y, (float)(x + w), (float)(y + h));
}

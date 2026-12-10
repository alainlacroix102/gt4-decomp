/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Writes a number string as CJK numerals into a u16 buffer: each digit, read from the right, is followed by its unit
 * glyph (ten, hundred, thousand from D_006B99B0, or the group unit every four digits, which is skipped when the whole
 * group is zero); a '1' before a unit is left out. Uses D_006B9980 for kind 0xD and D_006B9998 otherwise, then checks
 * the length against cap (func_004C8ED0) and copies the result out (func_004C8F08). Same style as func_004C5328 and
 * func_004C55D8. */
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

extern u16 D_006B9980[];
extern u16 D_006B9998[];
extern u16 D_006B99B0[];

extern "C" {
int func_004C9330(u8 *);
int func_004C8ED0(u16 *);
void func_004C8F08(u16 *, u16 *);
}

extern "C" void func_004C53E8(u16 *out, u8 *str, int kind, u32 cap)
{
    u16 buf[40];
    u16 *w = buf;
    u16 *tbl;
    int len;
    int i;
    u8 *p;
    u16 d;
    int r;
    u16 u;

    if (kind == 0xD) {
        tbl = D_006B9980;
    } else {
        tbl = D_006B9998;
    }
    len = func_004C9330(str);
    p = str + len - 1;
    if (*p != '0') {
        *w++ = tbl[*p - '0'];
    }
    p--;
    for (i = 1; i < len; i++, p--) {
        d = 0;
        if (*p != '0') {
            d = tbl[*p - '0'];
        }
        r = i % 4;
        if (r == 0) {
            u8 *q = p;
            int n = 0;
            if (q != str && *q == '0') {
                do {
                    n++;
                    q--;
                    if (n >= 4) break;
                    if (q == str) break;
                } while (*q == '0');
            }
            if (n == 4) continue;
            *w++ = D_006B99B0[i / 4 + 1];
            if (d != 0) {
                *w++ = d;
            }
        } else {
            if (*p == '0') continue;
            if (r == 1) {
                u = tbl[10];
            } else {
                u = D_006B99B0[r - 2];
            }
            *w++ = u;
            if (*p != '1') {
                *w++ = d;
            }
        }
    }
    *w = 0;
    if (cap < (u32)(func_004C8ED0(buf) * 2 + 2)) {
        *out = 0;
        return;
    }
    func_004C8F08(out, buf);
}

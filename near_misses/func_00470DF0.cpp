/* NOT MATCHING: 8 of 224 instructions differ. Not part of the build.
   JPEG-style decoder setup: libjpeg-style quality scaling of two const base tables into three
   quant tables, clamp to 1..255, then scale[j][k] = fixmul15(row, 0x5A82) / quant.
   The 8 rows are the clamp loop's registers (retail value in a3, pointer in a0; here v0, a1):
   retail's clamp value is one global pseudo with the quality scale factor. Reusing `scale` as the
   clamp temporary matches all 224, but that is a temporary reused for an unrelated value, so it is
   not filed. Tried: clamp helpers, ternaries, else-if, a quant row pointer (17-74). */
#include "types.h"

struct Factor {
    s32 h;
    s32 v;
};

struct Sampling {
    Factor comp[3];
};

struct Decoder {
    s32 state;
    s32 error;
    s32 ready;
    Sampling sampling;
    s32 maxH;
    s32 maxV;
    s32 minH;
    s32 minV;
    s32 cosTable[8][8];
    s32 quant[3][64];
    s32 scale[3][64];
    void *planes[3];
    char pad740[0x840 - 0x740];
    s32 counters[3];
};

extern const s32 D_006ABAB8[64];
extern const s32 D_006ABBB8[64];

extern "C" {
void func_00470D60(Decoder *self);
s32 func_00471F90(Sampling *sampling);
s32 func_00471F10(Sampling *sampling);
s32 func_00471F30(Sampling *sampling);
s32 func_00471F50(Sampling *sampling);
s32 func_00471F70(Sampling *sampling);
void *func_00575DC8(int) throw();

static inline s32 fixmul15(s32 a, s32 b) {
    if (a < 0) {
        a = -a;
        b = -b;
    }
    return (a >> 15) * b + (((a & 0x7FFF) * b) >> 15);
}

s32 func_00470DF0(Decoder *self, Sampling *sampling, s32 quality) {
    s32 i;
    s32 j;
    s32 scale;
    s32 row;
    s32 col;
    s32 k;
    s32 rowScale;
    s32 value;

    func_00470D60(self);
    for (i = 2; i >= 0; i--) {
        self->counters[i] = 0;
    }
    if (!func_00471F90(sampling)) {
        self->state = 1;
        self->error = 1;
        return 0;
    }
    self->sampling = *sampling;
    self->maxH = func_00471F10(sampling);
    self->maxV = func_00471F30(sampling);
    self->minH = func_00471F50(sampling);
    self->minV = func_00471F70(sampling);
    for (i = 0; i < 3; i++) {
        Factor *f = &self->sampling.comp[i];
        self->planes[i] = func_00575DC8(f->h * f->v * 256);
        if (self->planes[i] == 0) {
            self->state = 2;
            self->error = 1;
            return 0;
        }
    }
    if (quality >= 50) {
        scale = 100 - quality;
        if (scale < 0) scale = 0;
        for (i = 0; i < 64; i++) {
            self->quant[0][i] = D_006ABAB8[i] * scale / 50;
            self->quant[1][i] = D_006ABBB8[i] * scale / 50;
            self->quant[2][i] = D_006ABBB8[i] * scale / 50;
        }
    } else {
        scale = quality;
        if (scale <= 0) scale = 1;
        for (i = 0; i < 64; i++) {
            self->quant[0][i] = D_006ABAB8[i] * 50 / scale;
            self->quant[1][i] = D_006ABBB8[i] * 50 / scale;
            self->quant[2][i] = D_006ABBB8[i] * 50 / scale;
        }
    }
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 64; i++) {
            value = self->quant[j][i];
            if (value <= 0) value = 1;
            if (value > 255) value = 255;
            self->quant[j][i] = value;
        }
        rowScale = 0x5A82;
        k = 0;
        for (row = 0; row < 8; row++) {
            s32 s = fixmul15(rowScale, 0x5A82);
            for (col = 0; col < 8; col++) {
                self->scale[j][k] = s / self->quant[j][k];
                k++;
                s = rowScale;
            }
            rowScale = 0x8000;
        }
    }
    self->error = 0;
    self->ready = 1;
    return 1;
}
}

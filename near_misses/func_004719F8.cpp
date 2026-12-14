/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 61 of 304 instructions differ. Not part of the build.
   libjpeg 6b jidctfst.c (AAN fast inverse DCT) as Polyphony built it: RIGHT_SHIFT_IS_UNSIGNED, MULTIPLY
   without rounding, IDESCALE through IRIGHT_SHIFT, PASS1_BITS 2, OR-ed AC-zero tests, output masked
   by RANGE_MASK through D_006AC9D0 + 128 with an int stride.
   The 61 rows are register choices only: retail keeps the OR-ed AC test in the same register as tmp0
   ($t3) in both passes. Writing the test as `tmp0 = in[1] | ... | in[7]; if (tmp0 == 0)` (tmp0
   reused before it takes the DC term) matches all 304, but that is a temporary reused for an
   unrelated value, so it is not filed. The pure libjpeg form (OR inline in the if) is 143. */
typedef int s32;

struct QuantTable { s32 q[64]; s32 pad[2]; };
struct JpegDecoder {
    char pad0[0x130];
    QuantTable quant[3];    /* 0x130 */
    char pad448[0x45C - 0x448];
    s32 block[3][64];       /* 0x45C */
    s32 coef[3][64];        /* 0x75C */
};

extern unsigned char D_006AC9D0[];

#define DCTSIZE 8
#define DCTSIZE2 64
#define CONST_BITS 8
#define PASS1_BITS 2
#define FIX_1_082392200 ((s32) 277)
#define FIX_1_414213562 ((s32) 362)
#define FIX_1_847759065 ((s32) 473)
#define FIX_2_613125930 ((s32) 669)
#define RIGHT_SHIFT(x, shft) \
    ((shift_temp = (x)) < 0 ? \
     (shift_temp >> (shft)) | ((~((s32) 0)) << (32 - (shft))) : \
     (shift_temp >> (shft)))
#define DESCALE(x, n) RIGHT_SHIFT(x, n)
#define MULTIPLY(var, const) ((s32) DESCALE((var) * (const), CONST_BITS))
#define DEQUANTIZE(coef, quantval) ((coef) * (quantval))
#define DCTELEMBITS 32
#define IRIGHT_SHIFT(x, shft) \
    ((shift_temp = (x)) < 0 ? \
     (shift_temp >> (shft)) | ((~((s32) 0)) << (DCTELEMBITS - (shft))) : \
     (shift_temp >> (shft)))
#define IDESCALE(x, n) ((int) IRIGHT_SHIFT((x) + (1 << ((n) - 1)), n))
#define RANGE_MASK 0x3FF

extern "C" void func_004719F8(JpegDecoder *self, s32 c, s32 *output, s32 stride)
{
    s32 tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6, tmp7;
    s32 tmp10, tmp11, tmp12, tmp13;
    s32 z5, z10, z11, z12, z13;
    s32 ac;
    s32 *inptr;
    s32 *quantptr;
    s32 *wsptr;
    s32 *outptr;
    unsigned char *range_limit = D_006AC9D0 + 128;
    s32 ctr;
    s32 workspace[DCTSIZE2];
    s32 shift_temp;

    inptr = self->coef[c];
    quantptr = self->quant[c].q;
    wsptr = workspace;
    for (ctr = DCTSIZE; ctr > 0; ctr--) {
        ac = inptr[DCTSIZE*1] | inptr[DCTSIZE*2] | inptr[DCTSIZE*3] | inptr[DCTSIZE*4] |
               inptr[DCTSIZE*5] | inptr[DCTSIZE*6] | inptr[DCTSIZE*7];
        if (ac == 0) {
            s32 dcval = DEQUANTIZE(inptr[DCTSIZE*0], quantptr[DCTSIZE*0]);

            wsptr[DCTSIZE*0] = dcval;
            wsptr[DCTSIZE*1] = dcval;
            wsptr[DCTSIZE*2] = dcval;
            wsptr[DCTSIZE*3] = dcval;
            wsptr[DCTSIZE*4] = dcval;
            wsptr[DCTSIZE*5] = dcval;
            wsptr[DCTSIZE*6] = dcval;
            wsptr[DCTSIZE*7] = dcval;

            inptr++;
            quantptr++;
            wsptr++;
            continue;
        }

        tmp0 = DEQUANTIZE(inptr[DCTSIZE*0], quantptr[DCTSIZE*0]);
        tmp1 = DEQUANTIZE(inptr[DCTSIZE*2], quantptr[DCTSIZE*2]);
        tmp2 = DEQUANTIZE(inptr[DCTSIZE*4], quantptr[DCTSIZE*4]);
        tmp3 = DEQUANTIZE(inptr[DCTSIZE*6], quantptr[DCTSIZE*6]);

        tmp10 = tmp0 + tmp2;
        tmp11 = tmp0 - tmp2;

        tmp13 = tmp1 + tmp3;
        tmp12 = MULTIPLY(tmp1 - tmp3, FIX_1_414213562) - tmp13;

        tmp0 = tmp10 + tmp13;
        tmp3 = tmp10 - tmp13;
        tmp1 = tmp11 + tmp12;
        tmp2 = tmp11 - tmp12;

        tmp4 = DEQUANTIZE(inptr[DCTSIZE*1], quantptr[DCTSIZE*1]);
        tmp5 = DEQUANTIZE(inptr[DCTSIZE*3], quantptr[DCTSIZE*3]);
        tmp6 = DEQUANTIZE(inptr[DCTSIZE*5], quantptr[DCTSIZE*5]);
        tmp7 = DEQUANTIZE(inptr[DCTSIZE*7], quantptr[DCTSIZE*7]);

        z13 = tmp6 + tmp5;
        z10 = tmp6 - tmp5;
        z11 = tmp4 + tmp7;
        z12 = tmp4 - tmp7;

        tmp7 = z11 + z13;
        tmp11 = MULTIPLY(z11 - z13, FIX_1_414213562);

        z5 = MULTIPLY(z10 + z12, FIX_1_847759065);
        tmp10 = MULTIPLY(z12, FIX_1_082392200) - z5;
        tmp12 = MULTIPLY(z10, - FIX_2_613125930) + z5;

        tmp6 = tmp12 - tmp7;
        tmp5 = tmp11 - tmp6;
        tmp4 = tmp10 + tmp5;

        wsptr[DCTSIZE*0] = tmp0 + tmp7;
        wsptr[DCTSIZE*7] = tmp0 - tmp7;
        wsptr[DCTSIZE*1] = tmp1 + tmp6;
        wsptr[DCTSIZE*6] = tmp1 - tmp6;
        wsptr[DCTSIZE*2] = tmp2 + tmp5;
        wsptr[DCTSIZE*5] = tmp2 - tmp5;
        wsptr[DCTSIZE*4] = tmp3 + tmp4;
        wsptr[DCTSIZE*3] = tmp3 - tmp4;

        inptr++;
        quantptr++;
        wsptr++;
    }

    wsptr = workspace;
    for (ctr = DCTSIZE; ctr > 0; ctr--) {
        outptr = output;
        ac = wsptr[1] | wsptr[2] | wsptr[3] | wsptr[4] | wsptr[5] | wsptr[6] | wsptr[7];
        if (ac == 0) {
            unsigned char dcval = range_limit[IDESCALE(wsptr[0], PASS1_BITS+3) & RANGE_MASK];

            outptr[0] = dcval;
            outptr[1] = dcval;
            outptr[2] = dcval;
            outptr[3] = dcval;
            outptr[4] = dcval;
            outptr[5] = dcval;
            outptr[6] = dcval;
            outptr[7] = dcval;

            wsptr += DCTSIZE;
            output += stride;
            continue;
        }

        tmp10 = wsptr[0] + wsptr[4];
        tmp11 = wsptr[0] - wsptr[4];

        tmp13 = wsptr[2] + wsptr[6];
        tmp12 = MULTIPLY(wsptr[2] - wsptr[6], FIX_1_414213562) - tmp13;

        tmp0 = tmp10 + tmp13;
        tmp3 = tmp10 - tmp13;
        tmp1 = tmp11 + tmp12;
        tmp2 = tmp11 - tmp12;

        z13 = wsptr[5] + wsptr[3];
        z10 = wsptr[5] - wsptr[3];
        z11 = wsptr[1] + wsptr[7];
        z12 = wsptr[1] - wsptr[7];

        tmp7 = z11 + z13;
        tmp11 = MULTIPLY(z11 - z13, FIX_1_414213562);

        z5 = MULTIPLY(z10 + z12, FIX_1_847759065);
        tmp10 = MULTIPLY(z12, FIX_1_082392200) - z5;
        tmp12 = MULTIPLY(z10, - FIX_2_613125930) + z5;

        tmp6 = tmp12 - tmp7;
        tmp5 = tmp11 - tmp6;
        tmp4 = tmp10 + tmp5;

        outptr[0] = range_limit[IDESCALE(tmp0 + tmp7, PASS1_BITS+3) & RANGE_MASK];
        outptr[7] = range_limit[IDESCALE(tmp0 - tmp7, PASS1_BITS+3) & RANGE_MASK];
        outptr[1] = range_limit[IDESCALE(tmp1 + tmp6, PASS1_BITS+3) & RANGE_MASK];
        outptr[6] = range_limit[IDESCALE(tmp1 - tmp6, PASS1_BITS+3) & RANGE_MASK];
        outptr[2] = range_limit[IDESCALE(tmp2 + tmp5, PASS1_BITS+3) & RANGE_MASK];
        outptr[5] = range_limit[IDESCALE(tmp2 - tmp5, PASS1_BITS+3) & RANGE_MASK];
        outptr[4] = range_limit[IDESCALE(tmp3 + tmp4, PASS1_BITS+3) & RANGE_MASK];
        outptr[3] = range_limit[IDESCALE(tmp3 - tmp4, PASS1_BITS+3) & RANGE_MASK];

        wsptr += DCTSIZE;
        output += stride;
    }
}

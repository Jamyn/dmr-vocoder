/*
 * mbelib's D-STAR decoder (ref/mbelib, ambe3600x2400.c; ref/dsd's dW/dX interleave) on the same input as dstar_cli,
 * for py/dstar_check.py: dstar_mbelib in.ambe out.raw (8 kHz PCM, mbelib's float output x MBELIB_GAIN).
 * Prints the frames and the Golay corrections (C0 + C1).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mbelib.h"
#define _MAIN /* dstar_const.h defines its tables then */
#include "dstar_const.h"

#define MBELIB_GAIN 7.0f /* dsd's default output gain */

int main(int argc, char **argv)
{
    if (argc != 3) {
        fprintf(stderr, "usage: dstar_mbelib in.ambe out.raw\n");
        return 2;
    }
    FILE *fi = fopen(argv[1], "rb"), *fo = fopen(argv[2], "wb");
    if (!fi || !fo) {
        fprintf(stderr, "cannot open files\n");
        return 1;
    }
    char magic[4];
    if (fread(magic, 1, 4, fi) != 4 || memcmp(magic, "AMBE", 4)) {
        fseek(fi, 0, SEEK_SET);
    }
    mbe_parms cur, prev, enh;
    mbe_initMbeParms(&cur, &prev, &enh);
    unsigned char b[9];
    long frames = 0, errs = 0;
    while (fread(b, 1, 9, fi) == 9) {
        char fr[4][24], d[49], es[64];
        float a[160];
        short s[160];
        int e1 = 0, e2 = 0;
        memset(fr, 0, sizeof(fr));
        for (int i = 0; i < 72; i++) {
            fr[dW[i]][dX[i]] = (char)((b[i / 8] >> (i % 8)) & 1); /* each byte LSB first */
        }
        mbe_processAmbe3600x2400Framef(a, &e1, &e2, es, fr, d, &cur, &prev, &enh, 3);
        errs += e1;
        for (int i = 0; i < 160; i++) {
            float x = a[i] * MBELIB_GAIN;
            s[i] = (short)(x > 32767 ? 32767 : x < -32768 ? -32768 : x);
        }
        fwrite(s, 2, 160, fo);
        frames++;
    }
    printf("%ld frames, %ld bit errors corrected\n", frames, errs);
    fclose(fi);
    fclose(fo);
    return 0;
}

/*
 * D-STAR AMBE 3600x2400 on the PC: dstar_cli in.ambe out.raw / dstar_cli enc in.raw out.ambe
 * decoding: 9-byte voice frames as on air (an ircDDBGateway .ambe file: its "AMBE" magic is skipped) -> 8 kHz
 * 16-bit PCM; encoding: 8 kHz 16-bit PCM -> the frames (no magic).
 * Prints the frames, the C0 / C1 bit errors corrected and the frame kinds (V voice, R repeat, T tone, M mute).
 */
#include <stdio.h>
#include <string.h>

#include "ambe.h"

static int encode(const char *in, const char *out)
{
    FILE *fi = fopen(in, "rb"), *fo = fopen(out, "wb");
    if (!fi || !fo) {
        fprintf(stderr, "cannot open files\n");
        return 1;
    }
    static ambe_encoder enc;
    ambe_enc_init_dstar(&enc);
    int16_t pcm[AMBE_N];
    uint8_t f[9];
    long frames = 0;
    while (fread(pcm, 2, AMBE_N, fi) == AMBE_N) {
        if (ambe_enc_frame(&enc, pcm, f)) {
            fwrite(f, 1, 9, fo);
            frames++;
        }
    }
    memset(pcm, 0, sizeof(pcm));
    for (int i = 0; i < AMBE_ENC_DELAY; i++) {
        if (ambe_enc_frame(&enc, pcm, f)) {
            fwrite(f, 1, 9, fo);
            frames++;
        }
    }
    printf("%ld frames encoded\n", frames);
    fclose(fi);
    fclose(fo);
    return 0;
}

int main(int argc, char **argv)
{
    if ((argc == 4) && !strcmp(argv[1], "enc")) {
        return encode(argv[2], argv[3]);
    }
    if (argc != 3) {
        fprintf(stderr, "usage: dstar_cli in.ambe out.raw | dstar_cli enc in.raw out.ambe\n");
        return 2;
    }
    FILE *fi = fopen(argv[1], "rb"), *fo = fopen(argv[2], "wb");
    if (!fi || !fo) {
        fprintf(stderr, "cannot open files\n");
        return 1;
    }
    uint8_t in[9];
    char magic[4];
    if (fread(magic, 1, 4, fi) != 4 || memcmp(magic, "AMBE", 4)) {
        fseek(fi, 0, SEEK_SET);
    }
    static ambe_decoder dec;
    ambe_dec_init(&dec);
    int16_t pcm[AMBE_N];
    long frames = 0, errs = 0, kinds[128] = {0};
    while (fread(in, 1, 9, fi) == 9) {
        uint8_t d49[49];
        errs += ambe_dstar_decode_frame(in, d49);
        kinds[ambe_dec_frame_dstar(&dec, in, pcm) & 127]++;
        fwrite(pcm, 2, AMBE_N, fo);
        frames++;
    }
    printf("%ld frames, %ld bit errors corrected; V %ld R %ld T %ld M %ld\n", frames, errs, kinds['V'], kinds['R'],
           kinds['T'], kinds['M']);
    fclose(fi);
    fclose(fo);
    return 0;
}

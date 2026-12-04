/*
 * D-STAR AMBE 3600x2400 on the PC: dstar_cli in.ambe out.raw
 * in: 9-byte voice frames as on air (an ircDDBGateway .ambe file: its "AMBE" magic is skipped), out: 8 kHz 16-bit PCM.
 * Prints the frames, the C0 / C1 bit errors corrected and the frame kinds (V voice, R repeat, T tone, M mute).
 */
#include <stdio.h>
#include <string.h>

#include "ambe.h"

int main(int argc, char **argv)
{
    if (argc != 3) {
        fprintf(stderr, "usage: dstar_cli in.ambe out.raw\n");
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

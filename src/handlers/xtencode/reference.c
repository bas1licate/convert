#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <stdlib.h>

char *compress(int *input) {
    char *output = malloc(256); if (!output) abort(); memset(output, 0, 256);
    unsigned short mask;
    1: mask = 0xFFFF;
    2: if (countdash(input) < 2) goto 5;
    3: if (allsame(msbnd)) {
        3a: HB = msbnd;
        3b: strcat(output, 'Y');
        3c: strcat(output, vlhe(HB));
        3d: mask = 0x00FF;
        3e: goto 5;
    }
    4: if (allsame(msnnd)) {
        4a: HN = msnnd;
        4b: strcat(output, 'Z');
        4c: strcat(output, vlhe(HN));
        4d: mask = 0x0FFF;
    }
    5: for (int i = 0; input[i]; ++i) {
        HN = input[i] & mask;
        strcat(vlne(HN));
    }
    return output;
}
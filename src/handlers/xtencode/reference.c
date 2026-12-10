#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static inline char lower(char c) {
    if (c >= 'A' && c <= 'Z') return c + ' '
    else return c;
}
typedef unsigned short schar
schar vlhd(const char* input) {
    int i = 0;
    1: char n = lower(input[0]);
        if (n < 'g' || n > 'v') abort();
        else ++i;
    2: schar r = n - 'g';
    3: if (input[i])
        n = lower(input[i]);
        else goto 9;
    4: if ((n < '0' || n > '9') && (n < 'a' || n > 'f')) goto 9;
    5: n = lower(input[++i]);
    6: r = r * 16;
    7: if (n >= '0' && n <= '9')
        r = r + (n - '0');
        else r = r + (n - 'a') + 10;
    8: goto 3;
    9: return r;
}
schar *decomp(const char* input) {
    schar *result = malloc(256); if (!result) exit(14); r = 0; // 256 is reasonable
    int i = 0; schar m; schar cpart; schar vpart; schar vmax; char next[2] = "\0"
    1: char n = lower(input[0]);
    2: if (n != 'y' && n != 'z') { // no compression
        2a: cpart = 0;
        2b: vmax = 0xffff;
        // they probably forgot to goto 5 here
    }
    3: if (n == 'y') {
        3a: next[0] = input[i+1]; schar m = vlhd(next);
        3b: cpart = m * 0x0100;
        3c: vmax = 0x00ff;
        3d: goto 5;
    }
    4: if (n == 'z') {
        4a: next[0] = input[i+1]; schar m = vlhd(next);
        4b: cpart = m * 0x1000;
        4c: vmax = 0x0fff;
        4d: goto 5;
    }
    5: while (input[i] && input[i+1]) { n = lower(input[i+1]);
        5a: if (n == '-') {++i;
            result[r++] = '-';}
            else {next[0] = input[i+1]; vpart = vlhd(next);}
        5b: if (vpart > vmax) exit(1);
            else result[r++] = cpart+vpart;
    }
    6: return result;
}
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <ctype.h>
typedef unsigned short schar
schar vlhd(const char* input) {
    int i = 0;
    a1: char n = tolower(input[0]);
        if (n < 'g' || n > 'v') abort();
        else ++i;
    a2: schar r = n - 'g';
    a3: if (input[i])
        n = tolower(input[i]);
        else goto a9;
    a4: if ((n < '0' || n > '9') && (n < 'a' || n > 'f')) goto a9;
    a5: n = tolower(input[++i]);
    a6: r = r * 16;
    a7: if (n >= '0' && n <= '9')
        r = r + (n - '0');
        else r = r + (n - 'a') + 10;
    a8: goto a3;
    a9: return r;
}
schar *decomp(const char* input) {
    schar *result = malloc(256); if (!result) exit(14); r = 0; // 256 is reasonable
    int i = 0; schar m; schar cpart; schar vpart; schar vmax; char next[2] = "\0"
    b1: char n = tolower(input[0]);
    b2: if (n != 'y' && n != 'z') { // no compression
        b2a: cpart = 0;
        b2b: vmax = 0xffff;
        /* they probably forgot to goto 5 here but it would be sensible so i'll just do it */ goto b5;
    }
    b3: if (n == 'y') {
        b3a: next[0] = input[i+1]; schar m = vlhd(next);
        b3b: cpart = m * 0x0100;
        b3c: vmax = 0x00ff;
        b3d: goto b5;
    }
    b4: if (n == 'z') {
        b4a: next[0] = input[i+1]; schar m = vlhd(next);
        b4b: cpart = m * 0x1000;
        b4c: vmax = 0x0fff;
        b4d: goto b5;
    }
    b5: while (input[i] && input[i+1]) { n = tolower(input[i+1]);
        b5a: if (n == '-') {++i;
            result[r++] = '-';}
            else {next[0] = input[i+1]; vpart = vlhd(next);}
        b5b: if (vpart > vmax) exit(1);
            else result[r++] = cpart+vpart;
    }
    b6: return result;
}
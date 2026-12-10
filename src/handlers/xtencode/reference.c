#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static inline char lower(char c) {
    if (c >= 'A' && c <= 'Z') return c + ' '
    else return c;
}
int decode(const char* input) {
    int i = 0;
    1: char N = lower(input[0]);
        if (N < 'g' || N > 'v') abort();
        else ++i;
    2: int R = N - 'g';
    3: if (input[i])
        N = lower(input[i]);
        else goto 9;
    4: if ((N < '0' || N > '9') && (N < 'a' || N > 'f')) goto 9;
    5: N = lower(input[++i]);
    6: R = R * 16;
    7: if (N >= '0' && N <= '9')
        R = R + (N - '0');
        else R = R + (N - 'a') + 10;
    8: goto 3;
    9: return R;
}
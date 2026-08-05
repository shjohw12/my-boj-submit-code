#include <stdio.h>
using namespace std;

#define init(x) \
{ \
    scanf("%c%c%c%c%c%c%c%c ",&t1,&t2,&t3,&t4,&t5,&t6,&t7,&t8); \
    t1-='0';t2-='0';t3-='0';t4-='0';t5-='0';t6-='0';t7-='0';t8-='0'; \
    x += 128*t1 + 64*t2 + 32*t3 + 16*t4 + 8*t5 + 4*t6 + 2*t7 + t8; \
}

#define rotate(x, y) \
{ \
    if (y == 1) { \
        tmp = bool(x & 1); \
        x >>= 1; \
        x += 128*int(tmp); \
    } \
    else if (y == -1) { \
        tmp = bool(x & 128); \
        x <<= 1; \
        x += int(tmp); \
    } \
}

int main()
{
    unsigned char w[4];
    int rdir[4]; // -1 0 1
    char t1,t2,t3,t4,t5,t6,t7,t8;
    init(w[0]);
    init(w[1]);
    init(w[2]);
    init(w[3]);
    int k;
    scanf("%d", &k);
    while (k--) {
        int num, dir;
        scanf(" %d %d", &num, &dir);
        num--;
        int rdir[4] = {0,0,0,0};
        int tnum = num;
        int tdir = dir;
        rdir[tnum] = tdir;
        while (tnum > 0) {
            if ((bool(w[tnum] & 2)) == (bool(w[--tnum] & 32))) break;
            rdir[tnum] = (tdir *= -1);
        }
        tnum = num;
        tdir = dir;
        while (tnum < 3) {
            if ((bool(w[tnum] & 32)) == (bool(w[++tnum] & 2))) break;
            rdir[tnum] = (tdir *= -1);
        }
        bool tmp;
        rotate(w[0], rdir[0]);
        rotate(w[1], rdir[1]);
        rotate(w[2], rdir[2]);
        rotate(w[3], rdir[3]);
    }
    printf("%d", bool(w[0] & 128) + bool(w[1] & 128)*2
    + bool(w[2] & 128)*4+ bool(w[3] & 128)*8);
    return 0;
}
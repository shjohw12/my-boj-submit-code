using namespace std;
#include <stdio.h>

#define SWAP(a, b) \
{ \
    int t = P[a]; \
    P[a] = P[b]; \
    P[b] = t; \
}

int A[51][10];
int S[10];
int P[8];
int max = 0;
int N;

void game(void)
{
    S[1] = P[0] + 2;
    S[2] = P[1] + 2;
    S[3] = P[2] + 2;
    S[5] = P[3] + 2;
    S[6] = P[4] + 2;
    S[7] = P[5] + 2;
    S[8] = P[6] + 2;
    S[9] = P[7] + 2;

    int cur = 0;
    int run = 0;
    for (int i = 1; i <= N; i++) {
        int out = 0;
        bool _1 = false;
        bool _2 = false;
        bool _3 = false;
        while (out != 3) {
            if (cur == 9) cur = 0;
            cur++;
            switch(A[i][(S[cur])]) {
                case 0:
                    out++;
                    break;
                case 1:
                    if (_3) {
                        run++;
                        _3 = false;
                    }
                    if (_2) {
                        _3 = true;
                        _2 = false;
                    }
                    if (_1) _2 = true;
                    _1 = true;
                    break;
                case 2:
                    if (_3) {
                        run++;
                        _3 = false;
                    }
                    if (_2) {
                        run++;
                        _2 = false;
                    }
                    if (_1) {
                        _3 = true;
                        _1 = false;
                    }
                    _2 = true;
                    break;
                case 3:
                    if (_3) {
                        run++;
                        _3 = false;
                    }
                    if (_2) {
                        run++;
                        _2 = false;
                    }
                    if (_1) {
                        run++;
                        _1 = false;
                    }
                    _3 = true;
                    break;
                case 4:
                    run += int(_1) + int(_2) + int(_3) + 1;
                    _1 = false;
                    _2 = false;
                    _3 = false;
                    break;
            }
        }
    }
    if (run > max) max = run;
}

void perm(int idx)
{
    if (idx == 8) {
        game();
        return;
    }
    perm(idx + 1);
    for (int i = idx + 1; i < 8; i++) {
        SWAP(idx, i);
        perm(idx + 1);
        SWAP(idx, i);
    }
}

int main()
{
    scanf("%d", &N);

    for (int i = 1; i <= N; i++) {
        getchar();
        int *p = A[i];
        scanf("%d %d %d %d %d %d %d %d %d", p + 1, p + 2, p + 3,
        p + 4, p + 5, p + 6, p + 7, p + 8, p + 9);
    }

    S[4] = 1;
    for (int i = 0; i < 8; i++) P[i] = i;
    perm(0);
    printf("%d", max);
    return 0;
}
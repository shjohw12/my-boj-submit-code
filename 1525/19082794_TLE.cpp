#include <bits/stdc++.h>
using namespace std;
#define Swap(x, y) { \
    int Tmp = x; \
    x = y; \
    y = Tmp; \
}
#define pznum (a1 + a2*10 + a3*100 + a4*1000 + a5*10000 + a6*100000 + a7*1000000 + a8*10000000 + a9*100000000)

map <int, int> m;
int A[400000];
int main() {
    int P[9] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    int iter = 0;
    int a1, a2, a3, a4, a5, a6, a7, a8, a9;
    do {
        a1 = P[0], a2 = P[1], a3 = P[2], a4 = P[3], a5 = P[4], a6 = P[5],
        a7 = P[6], a8 = P[7], a9 = P[8];
        m[pznum] = iter++;
    } while (next_permutation(P, P + 9));
    scanf("%d %d %d %d %d %d %d %d %d", &a1, &a2, &a3, &a4, &a5, &a6, &a7, &a8, &a9);
    memset(A, -1, sizeof(A));
    A[m[pznum]] = 0;
    for (int i = 0;; i++) {
        for (int j = 0; j < 9; j++) P[j] = j;
        bool fin = true;
        do {
            a1 = P[0], a2 = P[1], a3 = P[2], a4 = P[3], a5 = P[4], a6 = P[5],
            a7 = P[6], a8 = P[7], a9 = P[8];
            if (A[m[pznum]] == i) {
                if ((a1 == 1) && (a2 == 2) && (a3 == 3) && (a4 == 4)
                && (a5 == 5) && (a6 == 6) && (a7 == 7) && (a8 == 8)) {
                    printf("%d", i);
                    exit(0);
                }
                int idx;
                if (a1 == 0) {
                    Swap(a1, a2);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                    Swap(a1, a2);
                    Swap(a1, a4);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                }
                else if (a2 == 0) {
                    Swap(a2, a1);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                    Swap(a2, a1);
                    Swap(a2, a3);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                    Swap(a2, a3);
                    Swap(a2, a5);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                }
                else if (a3 == 0) {
                    Swap(a3, a2);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                    Swap(a3, a2);
                    Swap(a3, a6);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                }
                else if (a4 == 0) {
                    Swap(a4, a1);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                    Swap(a4, a1);
                    Swap(a4, a5);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                    Swap(a4, a5);
                    Swap(a4, a7);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                }
                else if (a5 == 0) {
                    Swap(a5, a2);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                    Swap(a5, a2);
                    Swap(a5, a4);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                    Swap(a5, a4);
                    Swap(a5, a6);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                    Swap(a5, a6);
                    Swap(a5, a8);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                }
                else if (a6 == 0) {
                    Swap(a6, a3);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                    Swap(a6, a3);
                    Swap(a6, a5);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                    Swap(a6, a5);
                    Swap(a6, a9);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                }
                else if (a7 == 0) {
                    Swap(a7, a4);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                    Swap(a7, a4);
                    Swap(a7, a8);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                }
                else if (a8 == 0) {
                    Swap(a8, a5);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                    Swap(a8, a5);
                    Swap(a8, a7);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                    Swap(a8, a7);
                    Swap(a8, a9);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                }
                else {
                    Swap(a9, a6);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                    Swap(a9, a6);
                    Swap(a9, a8);
                    idx = m[pznum];
                    if (A[idx] < 0) {
                        A[idx] = i + 1;
                        fin = false;
                    }
                }
            }
        } while (next_permutation(P, P + 9));
        if (fin) break;
    }
    printf("-1");
    return 0;
}
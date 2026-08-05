#include <stdio.h>
#include <memory.h>
using namespace std;
int A[21][21];
int n;
unsigned res = -1;
int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        int *p = A[i];
        for (int j = 1; j <= n; j++) {
            scanf(" %d", p+j);
        }
    }
    for (int x = 1; x <= n; x++) {
        for (int y = 1; y <= n; y++) {
            for (int d1 = 1;; d1++) {
                if ((y - d1 < 1) ||
                (x + d1 > n)) break;
                for (int d2 = 1;; d2++) {
                    if ((x + d2 > n) ||
                    (x + d1 + d2 > n) ||
                    (y + d2 > n) ||
                    (y - d1 + d2 > n)) break;
                    int T[5] = {0, 0, 0, 0, 0};
                    bool added[21][21];
                    memset(added, false, sizeof(added));
                    for (int i = 0; i <= d1; i++) {
                        T[4] += A[x+i][y-i] + A[x+d2+i][y+d2-i];
                        added[x+i][y-i] = true;
                        added[x+d2+i][y+d2-i] = true;
                    }
                    for (int i = 1; i < d2; i++) {
                        T[4] += A[x+i][y+i] + A[x+d1+i][y-d1+i];
                        added[x+i][y+i] = true;
                        added[x+d1+i][y-d1+i] = true;
                    }
                    for (int i = x + 1; i < x + d2 + d1; i++) {
                        bool found = false;
                        for (int j = 1; j <= n; j++) {
                            if (!found) {
                                if (added[i][j]) found = true;
                            }
                            else {
                                if (added[i][j]) break;
                                else {
                                    T[4] += A[i][j];
                                    added[i][j] = true;
                                }
                            }
                        }
                    }
                    for (int i = 1; i < x+d1; i++) {
                        for (int j = 1; j <= y; j++) {
                            if (!added[i][j]) {
                                T[0] += A[i][j];
                                added[i][j] = true;
                            }
                        }
                    }
                    for (int i = 1; i <= x+d2; i++) {
                        for (int j = y+1; j <= n; j++) {
                            if (!added[i][j]) {
                                T[1] += A[i][j];
                                added[i][j] = true;
                            }
                        }
                    }
                    for (int i = x+d1; i <= n; i++) {
                        for (int j = 1; j < y-d1+d2; j++) {
                            if (!added[i][j]) {
                                T[2] += A[i][j];
                                added[i][j] = true;
                            }
                        }
                    }
                    for (int i = x+d2+1; i <= n; i++) {
                        for (int j = y-d1+d2; j <= n; j++) {
                            if (!added[i][j]) {
                                T[3] += A[i][j];
                                added[i][j] = true;
                            }
                        }
                    }
                    int min = T[0], max = T[0];
                    for (int i = 1; i < 5; i++) {
                        if (T[i] < min) min = T[i];
                        else if (T[i] > max) max = T[i];
                    }
                    if (max - min < res) res = max - min;
                }
            }
        }
    }
    printf("%d", res);
    return 0;
}
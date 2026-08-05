#include <stdio.h>
#include <memory.h>
using namespace std;
#define check(rr, cc) \
( \
        !((rr == 0) || (cc == 0) || \
        (rr == r+1) || (cc == c+1) || \
        ((cc == 1) && ((rr == crow) || (rr == crow - 1)))) \
)

int A[51][51];
int main()
{
    int r, c, t;
    int crow;
    scanf("%d %d %d", &r, &c, &t);
    for (int i = 1; i <= r; i++) {
        for (int j = 1; j <= c; j++) {
            int t;
            scanf(" %d", &t);
            if (t == 0) continue;
            if (t == -1) {
                crow = i;
                continue;
            }
            A[i][j] = t;
        }
    }

    while (t--) {
        int T[51][51];
        memset(T, 0, sizeof(T));
        for (int i = 1; i <= r; i++) {
            for (int j = 1; j <= c; j++) {
                if (A[i][j] > 0) {
                    int v = A[i][j] / 5;
                    if (check(i-1, j)) {
                        T[i-1][j] += v;
                        A[i][j] -= v;
                    }
                    if (check(i+1, j)) {
                        T[i+1][j] += v;
                        A[i][j] -= v;
                    }
                    if (check(i, j-1)) {
                        T[i][j-1] += v;
                        A[i][j] -= v;
                    }
                    if (check(i, j+1)) {
                        T[i][j+1] += v;
                        A[i][j] -= v;
                    }
                }
            }
        }

        for (int i = 1; i <= r; i++) {
            for (int j = 1; j <= c; j++) {
                if (T[i][j]) A[i][j] += T[i][j];
            }
        }

        for (int i = crow - 2; i >= 2; i--) {
            A[i][1] = A[i-1][1];
        }
        for (int i = 1; i <= c - 1; i++) {
            A[1][i] = A[1][i+1];
        }
        for (int i = 1; i <= crow - 2; i++) {
            A[i][c] = A[i+1][c];
        }
        for (int i = c; i >= 3; i--) {
            A[crow-1][i] = A[crow-1][i-1];
        }

        for (int i = crow + 1; i <= r - 1; i++) {
            A[i][1] = A[i+1][1];
        }
        for (int i = 1; i <= c - 1; i++) {
            A[r][i] = A[r][i+1];
        }
        for (int i = r; i >= crow + 1; i--) {
            A[i][c] = A[i-1][c];
        }
        for (int i = c; i >= 3; i--) {
            A[crow][i] = A[crow][i-1];
        }
        A[crow][2] = 0;
        A[crow-1][2] = 0;
    }

    int res = 0;
    for (int i = 1; i <= r; i++) {
        for (int j = 1; j <= c; j++) res += A[i][j];
    }
    printf("%d", res);
    return 0;
}
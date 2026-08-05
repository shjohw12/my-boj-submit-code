#include <stdio.h>
#include <memory.h>
using namespace std;
struct shark {
    int r;
    int c;
    int s;
    int z;
    int d;
    bool hunted;
};
int A[101][101];
shark B[10001];
int main()
{
    int row, col, m;
    scanf("%d %d %d", &row, &col, &m);
    for (int i = 1; i <= m; i++) {
        int r, c, s, d, z;
        scanf(" %d %d %d %d %d", &r, &c, &s, &d, &z);
        B[i].r = r;
        B[i].c = c;
        B[i].s = s;
        B[i].z = z;
        B[i].d = d;
        B[i].hunted = false;
        A[r][c] = i;
    }
    int res = 0;
    for (int i = 1; i <= col; i++) { // col
        for (int j = 1; j <= row; j++) { // row
            int t = A[j][i];
            if (t) {
                res += B[t].z;
                B[t].hunted = true;
                A[j][i] = 0;
                break;
            }
        }

        for (int k = 1; k <= m; k++) {
            if (B[k].hunted) continue;
            int r = B[k].r;
            int c = B[k].c;
            int d = B[k].d;
            int s = B[k].s;
            if (A[r][c]) {
                switch (d) {
                    case 1: {
                        if (s > r - 1) {
                            s -= r - 1;
                            int quo = (s - 1) / (row - 1);
                            int rem = (s - 1) % (row - 1);
                            if (quo % 2 == 0) {
                                B[k].d = 2;
                                B[k].r = 2 + rem;
                            }
                            else {
                                B[k].r = row - 1 - rem;
                            }
                        }
                        else {
                            B[k].r = r - s;
                        }
                    }
                    break;
                    case 2: {
                        if (s > row - r) {
                            s -= row - r;
                            int quo = (s - 1) / (row - 1);
                            int rem = (s - 1) % (row - 1);
                            if (quo % 2 == 0) {
                                B[k].d = 1;
                                B[k].r = row - 1 - rem;
                            }
                            else {
                                B[k].r = 2 + rem;
                            }
                        }
                        else {
                            B[k].r = r + s;
                        }
                    }
                    break;
                    case 3: {
                        if (s > col - c) {
                            s -= col - c;
                            int quo = (s - 1) / (col - 1);
                            int rem = (s - 1) % (col - 1);
                            if (quo % 2 == 0) {
                                B[k].d = 4;
                                B[k].c = col - 1 - rem;
                            }
                            else {
                                B[k].c = 2 + rem;
                            }
                        }
                        else {
                            B[k].c = c + s;
                        }
                    }
                    break;
                    case 4: {
                        if (s > c - 1) {
                            s -= c - 1;
                            int quo = (s - 1) / (col - 1);
                            int rem = (s - 1) % (col - 1);
                            if (quo % 2 == 0) {
                                B[k].d = 3;
                                B[k].c = 2 + rem;
                            }
                            else {
                                B[k].c = col - 1 - rem;
                            }
                        }
                        else {
                            B[k].c = c - s;
                        }
                    }
                    break;
                }
            }
        }
        memset(A, 0, sizeof(A));
        for (int k = 1; k <= m; k++) {
            if (B[k].hunted) continue;
            int r = B[k].r;
            int c = B[k].c;
            int t = A[r][c];
            if (t) {
                if (B[t].z > B[k].z) {
                    B[k].hunted = true;
                    continue;
                }
                else {
                    B[t].hunted = true;
                }
            }
            A[r][c] = k;
        }
    }

    printf("%d", res);
    return 0;
}
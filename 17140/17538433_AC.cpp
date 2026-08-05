#include <stdio.h>
#include <memory.h>
using namespace std;

int A[101][101];
int main()
{
    int r, c, k;
    scanf("%d %d %d", &r, &c, &k);

    for (int i = 1; i <= 3; i++) {
        int *p = A[i];
        for (int j = 1; j <= 3; j++) {
            scanf(" %d", p+j);
        }
    }
    int sec = 0, row = 3, col = 3;
    while (1) {
        if (sec > 100) {
            printf("-1");
            return 0;
        }
        if (A[r][c] == k) break;
        if (row >= col) {
            for (int i = 1; i <= row; i++) {
                int T[101];
                memset(T, 0, sizeof(T));
                int max = 0;
                int cnt = 0;
                int iter = 0;
                for (int j = 1; j <= col; j++) {
                    int t = A[i][j];
                    if (t > max) max = t;
                    T[t]++;
                    if (T[t] > cnt) cnt = T[t];
                }
                for (int j = 1; j <= cnt; j++) {
                    for (int k = 1; k <= max; k++) {
                        if (T[k] == j) {
                            A[i][++iter] = k;
                            A[i][++iter] = j;
                            if (iter == 100) break;
                        }
                    }
                    if (iter == 100) break;
                }
                memset(A[i] + iter + 1, 0, sizeof(int) * (100 - iter));
                if (iter > col) col = iter;
            }
        }
        else {
            for (int i = 1; i <= col; i++) {
                int T[101];
                memset(T, 0, sizeof(T));
                int max = 0;
                int cnt = 0;
                int iter = 0;
                for (int j = 1; j <= row; j++) {
                    int t = A[j][i];
                    if (t > max) max = t;
                    T[t]++;
                    if (T[t] > cnt) cnt = T[t];
                }
                for (int j = 1; j <= cnt; j++) {
                    for (int k = 1; k <= max; k++) {
                        if (T[k] == j) {
                            A[++iter][i] = k;
                            A[++iter][i] = j;
                            if (iter == 100) break;
                        }
                    }
                    if (iter == 100) break;
                }
                for (int j = iter + 1; j <= 100; j++) {
                    A[j][i] = 0;
                }
                if (iter > row) row = iter;
            }
        }
        sec++;
    }
    printf("%d", sec);
    return 0;
}
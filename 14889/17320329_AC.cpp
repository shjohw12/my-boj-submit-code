#include <stdio.h>
using namespace std;

int n;
int A[21][21];
bool B[21];
int C[11];
int D[11];
unsigned res = -1;
void f(int idx, int cnt)
{
    if (cnt == 0) {
        for (int i = 1, j = 1, k = 1; i <= n; i++) {
            if (B[i]) C[j++] = i;
            else D[k++] = i;
        }
        int t1 = 0, t2 = 0;
        for (int i = 1; i < n/2; i++) {
            for (int j = i+1; j <= n/2; j++) {
                t1 += A[C[i]][C[j]] + A[C[j]][C[i]];
                t2 += A[D[i]][D[j]] + A[D[j]][D[i]];
            }
        }
        int t = (t1 - t2 > 0) ? t1 - t2 : t2 - t1;
        if (t < res) res = t;
        return;
    }

    for (int i = idx; i <= n - cnt + 1; i++) {
        B[i] = true;
        f(i + 1, cnt - 1);
        B[i] = false;
    }
}
int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        int *p = A[i];
        for (int j = 1; j <= n; j++) {
            scanf(" %d", p + j);
        }
    }
    f(2, n/2);
    printf("%u", res);
    return 0;
}
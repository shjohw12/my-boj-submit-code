#include <stdio.h>
#include <stdlib.h>
using namespace std;
bool A[32][11];
int T[11];
int n, m, h;
void comb(int idx, int cnt, int lim)
{

    if (cnt == lim) {
        for (int i = 1; i <= n; i++) {
            T[i] = i;
        }
        for (int i = 1; i <= h; i++) {
            for (int j = 1; j <= n; j++) {
                if (A[i][T[j]]) T[j]++;
                else if (A[i][T[j]-1]) T[j]--;
            }
        }
        bool match = true;
        for (int i = 1; i <= n; i++) {
            if (T[i] != i) {
                match = false;
                break;
            }
        }
        if (match) {
            printf("%d", lim);
            exit(0);
        }
        return;
    }
    if (idx > (n-1)*h) return;
    int l = (n-1)*h - (lim-cnt-1);
    for (int i = idx; i <= l; i++) {
        int row = (i-1) / (n-1) + 1;
        int col = (i-1) % (n-1) + 1;
        if (A[row][col-1]) {
            comb(i + 1, cnt, lim);
            return;
        }
        if (A[row][col]) {
            if (col == n-1) comb(i + 1, cnt, lim);
            else comb(i + 2, cnt, lim);
            return;
        }
        if (A[row][col+1]) {
            if (col == n-2) comb(i + 2, cnt, lim);
            else comb(i + 3, cnt, lim);
            return;
        }
        A[row][col] = true;
        if (col == n-1) comb(i + 1, cnt + 1, lim);
        else comb(i + 2, cnt + 1, lim);
        A[row][col] = false;
    }
}

int main()
{
    scanf("%d %d %d", &n, &m, &h);
    while (m--) {
        int a, b;
        scanf(" %d %d", &a, &b);
        A[a][b] = true;
    }
    comb(1, 0, 0);
    comb(1, 0, 1);
    comb(1, 0, 2);
    comb(1, 0, 3);
    printf("-1");
    return 0;
}
#include <stdio.h>
using namespace std;
#define abs(a, b) ((a > b) ? (a - b) : (b - a))

int H[100];
int C[13];
int comb[13];
int hnum=0, cnum=0;
int n, m;
int res = 1000000000;

void check(void)
{
    int mind = 0;
    for (int i = 0; i < hnum; i++) {
        int idx = H[i];
        int hrow = (idx - 1) / n;
        int hcol = (idx - 1) % n + 1;
        int tmp = 1000000000;
        for (int i = 0; i < m; i++) {
            idx = comb[i];
            int crow = (idx - 1) / n;
            int ccol = (idx - 1) % n + 1;
            int d = abs(hrow, crow) + abs(hcol, ccol);
            if (tmp > d) tmp = d;
        }
        mind += tmp;
    }
    if (mind < res) res = mind;
}

void combfun(int idx, int cnt)
{
    if (cnt == m) {
        check();
        return;
    }

    for (int i = idx; i <= cnum - m + cnt; i++) {
        comb[cnt] = C[i];
        combfun(i + 1, cnt + 1);
    }
}

int main()
{
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int t;
            scanf(" %d", &t);
            if (t==1) H[hnum++] = i*n+j;
            else if (t==2) C[cnum++] = i*n+j;
        }
    }
    combfun(0, 0);
    printf("%d", res);
    return 0;
}
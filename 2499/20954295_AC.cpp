#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 25;

int n, allsum;
int A[N][N], sum[N][N], resv[N];
bitset<40001> able[N][N];

void f(int x, int y, int val) {
    if (able[x][y][val]) return;
    able[x][y][val] = true;
    if (x == 1) return;
    for (int i=y; i>=0; i--) {
        f(x-1, i, val+sum[x-1][i]);
    }
}

void g(int x, int y, int val) {
    resv[x] = y;
    if (x == n) return;
    for (int i=y; i<=n; i++) {
        if (able[x+1][i][val-sum[x][y]]) {
            g(x+1, i, val-sum[x][y]);
            return;
        }
    }
}

int main() {
    scanf("%d", &n);
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            int a;
            scanf("%d", &a);
            allsum += A[j][n+1-i] = a;
        }
    }
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) sum[i][j] = sum[i][j-1] + A[i][j];
    }
    for (int i=0; i<=n; i++) f(n, i, sum[n][i]);
    int res = (allsum & 1) ? -1 : -2;
    while (1) {
        res += 2;
        int cur = (allsum + res) / 2;
        int i;
        if (cur <= 40000) {
            for (i=0; i<=n; i++) if (able[1][i][cur]) {
                g(1, i, cur);
                break;
            }
            if (i<=n) break;
        }
        cur = (allsum - res) / 2;
        if (cur >= 0) {
            for (i=0; i<=n; i++) if (able[1][i][cur]) {
                g(1, i, cur);
                break;
            }
            if (i<=n) break;
        }
    }
    printf("%d\n", res);
    for (int i=1; i<=n; i++) printf("%d ", resv[i]);
    return 0;
}
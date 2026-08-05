#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 305;
const int inf = 1e9;

pii dp[N][N];
int csum[N];

int f(int i, int j) {
    return csum[j] - csum[i-1];
}

int main() {
    int n, m, sum;
    scanf("%d%d%d", &n,&m,&sum);
    csum[1] = sum;
    for (int i=2; i<=n; i++) {
        int a;
        scanf("%d", &a);
        sum += a;
        csum[i] = sum;
    }
    for (int i=1; i<=n; i++) dp[1][i] = {f(i, n), n};
    for (int i=2; i<=m; i++) {
        for (int j=1; j<=n; j++) {
            int minsum = inf, minidx;
            for (int k=j; k<=n; k++) {
                if (i-1 > n-k) break;
                int cursum = max(f(j, k), dp[i-1][k+1].fi);
                if (cursum < minsum) {
                    minsum = cursum, minidx = k;
                }
            }
            dp[i][j] = {minsum, minidx};
        }
    }
    printf("%d\n", dp[m][1]);
    int idx = 1;
    while (m) {
        printf("%d ", dp[m][idx].se - idx + 1);
        idx = dp[m--][idx].se+1;
    }
    return 0;
}
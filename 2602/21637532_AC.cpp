#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e6+5;

char K[25], A[2][105];
int k, n, dp[105][25][2];

int f(int idx, int kidx, int type) {
    if (kidx > k) return 1;
    if (n-idx < k-kidx) return 0;
    if (dp[idx][kidx][type] >= 0) return dp[idx][kidx][type];
    int ret = 0;
    for (int i=idx; i<=n; i++) {
        if (A[type][i] == K[kidx]) {
            ret += f(i+1, kidx+1, type^1);
        }
    }
    return dp[idx][kidx][type] = ret;
}

int main() {
    scanf("%s %s %s", K+1, A[0]+1, A[1]+1);
    k = strlen(K+1), n = strlen(A[0]+1);
    memset(dp, -1, sizeof(dp));
    printf("%d\n", f(1, 1, 0) + f(1, 1, 1));
    return 0;
}
#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e6+5;

pii A[105];
int n, dp[105][10005];

int f(int idx, int k) {
    if (k == 0) return 1;
    if (idx > n) return 0;
    if (dp[idx][k] >= 0) return dp[idx][k];
    int ret = 0;
    for (int i=0; i<=A[idx].se; i++) {
        if (k-A[idx].fi*i < 0) break;
        ret += f(idx+1, k-A[idx].fi*i);
    }
    return dp[idx][k] = ret;
}

int main() {
    int k; scanf("%d%d",&k,&n);
    for (int i=1; i<=n; i++) scanf("%d%d", &A[i].fi, &A[i].se);
    sort(A+1, A+n+1);
    memset(dp, -1, sizeof(dp));
    printf("%d\n", f(1, k));
    return 0;
}
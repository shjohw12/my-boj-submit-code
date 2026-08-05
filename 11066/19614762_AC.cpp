#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define fi first
#define se second
#define Swap(x, y, Type) { \
    Type Tmp = (x); \
    (x) = (y); \
    (y) = Tmp; \
}
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 501;

int A[nsize];
int sum[nsize];
int dp[nsize][nsize];

int f(int l, int r) {
    if (dp[l][r]) return dp[l][r];
    if (l + 1 == r) return dp[l][r] = A[l] + A[r];
    if (l == r) return 0;
    int res = f(l, l) + f(l+1, r);
    for (int i = l+1; i <= r-1; i++) {
        res = min(res, f(l, i) + f(i+1, r));
    }
    return dp[l][r] = res + sum[r] - sum[l-1];
}

int main() {
    int TC;
    scanf("%d", &TC);
    while (TC--) {
        int n;
        scanf(" %d", &n);
        memset(sum, 0, sizeof(n+1));
        for (int i = 1; i <= n; i++) {
            int t;
            scanf(" %d", &t);
            A[i] = t;
            sum[i] = sum[i-1] + t;
            memset(dp[i], 0, sizeof(int)*(n+1));
        }
        printf("%d\n", f(1, n));
    }
    return 0;
}
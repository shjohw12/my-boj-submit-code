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
const int nsize = 201;
const int R = 1e9;

int dp[nsize][nsize];

int f(int cnt, int sum) {
    if (cnt == 1) return 1;
    if (dp[cnt][sum]) return dp[cnt][sum];
    int res = 0;
    for (int i = 0; i <= sum; i++) {
        res = (res + f(cnt-1, sum-i)) % R;
    }
    return dp[cnt][sum] = res;
}

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    printf("%d", f(k, n));
    return 0;
}
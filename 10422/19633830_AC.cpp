#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define Swap(x, y, Type) { \
    Type Tmp = (x); \
    (x) = (y); \
    (y) = Tmp; \
}
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 5e3+1;
const int R = 1e9+7;

int n;
int dp[nsize][nsize];

int f(int rem, int lpar) {
    if (lpar > rem) return 0;
    if (rem == 0) return 1;
    if (dp[rem][lpar] >= 0) return dp[rem][lpar];
    return dp[rem][lpar] = ((f(rem - 1, lpar + 1) % R) +
    ((lpar > 0) ? (f(rem - 1, lpar - 1) % R) : 0)) % R;
}

int main() {
    int TC;
    scanf("%d", &TC);
    memset(dp, -1, sizeof(dp));
    while (TC--) {
        scanf(" %d", &n);
        if (n & 1) printf("0\n");
        else printf("%d\n", f(n, 0));
    }
    return 0;
}
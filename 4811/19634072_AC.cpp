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
const int nsize = 31;

ll dp[nsize][nsize];

ll f(int w, int h) {
    if (w + h == 0) return 1;
    if (dp[w][h]) return dp[w][h];
    ll res = 0;
    if (w > 0) res += f(w-1, h+1);
    if (h > 0) res += f(w, h-1);
    return dp[w][h] = res;
}

int main() {
    while (1) {
        int n;
        scanf(" %d", &n);
        if (n == 0) break;
        printf("%lld\n", f(n, 0));
    }
    return 0;
}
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
const int nsize = 51;
const int R = 1e9+7;

int dp[nsize][nsize][nsize][nsize];

int f(int n, int a, int b, int c) {
    if (a + b + c == 0 || n == 0) {
        if (a + b + c == 0 && n == 0) return 1;
        return 0;
    }
    if (dp[n][a][b][c] >= 0) return dp[n][a][b][c];
    int res = 0;
    if (a > 0) {
        res += f(n - 1, a - 1, b, c);
        if (b > 0) {
            res = (res + f(n - 1, a - 1, b - 1, c)) % R;
            if (c > 0) res = (res + f(n - 1, a - 1, b - 1, c - 1)) % R;
        }
        if (c > 0) res = (res + f(n - 1, a - 1, b, c - 1)) % R;
    }
    if (b > 0) {
        res = (res + f(n - 1, a, b - 1, c)) % R;
        if (c > 0) res = (res + f(n - 1, a, b - 1, c - 1)) % R;
    }
    if (c > 0) res = (res + f(n - 1, a, b, c - 1)) % R;
    return dp[n][a][b][c] = res;
}

int main() {
    int n, a, b, c;
    scanf("%d %d %d %d", &n, &a, &b, &c);
    memset(dp, -1, sizeof(dp));
    printf("%d", f(n, a, b, c));
    return 0;
}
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
const int nsize = 61;

int dp[nsize][nsize][nsize];

int f(int a, int b, int c, int at) {
    if (a + b + c == 0) return at;
    if (a < b) Swap(a, b, int);
    if (a < c) Swap(a, c, int);
    if (b < c) Swap(b, c, int);
    if (dp[a][b][c]) return at + dp[a][b][c];
    int res = f(max(a - 9, 0), max(b - 3, 0), max(c - 1, 0), at + 1);
    res = min(res, f(max(a - 9, 0), max(b - 1, 0), max(c - 3, 0), at + 1));
    if (b > 0) {
        res = min(res, f(max(a - 3, 0), max(b - 9, 0), max(c - 1, 0), at + 1));
        res = min(res, f(max(a - 1, 0), max(b - 9, 0), max(c - 3, 0), at + 1));
    }
    if (c > 0) {
        res = min(res, f(max(a - 3, 0), max(b - 1, 0), max(c - 9, 0), at + 1));
        res = min(res, f(max(a - 1, 0), max(b - 3, 0), max(c - 9, 0), at + 1));
    }
    return (dp[a][b][c] = res - at) + at;
}

int main() {
    int n;
    scanf("%d", &n);
    int a = 0, b = 0, c = 0;
    scanf(" %d", &a);
    if (n > 1) scanf(" %d", &b);
    if (n > 2) scanf(" %d", &c);
    printf("%d\n", f(a, b, c, 0));
    return 0;
}
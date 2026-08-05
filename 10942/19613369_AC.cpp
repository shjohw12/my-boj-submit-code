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
const int nsize = 2e3+1;

int A[nsize];
int dp[nsize][nsize];

bool pal(int l, int r) {
    if (l >= r) return true;
    if (dp[l][r]) return (dp[l][r] > 0) ? true : false;
    if (A[l] != A[r]) {
        dp[l][r] = -1;
        return false;
    }
    bool next = pal(l+1, r-1);
    if (next) {
        dp[l][r] = 1;
        return true;
    }
    dp[l][r] = -1;
    return false;
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf(" %d", A+i);
    }
    int m;
    scanf(" %d", &m);
    while (m--) {
        int s, e;
        scanf(" %d %d", &s, &e);
        s--, e--;
        printf("%d\n", pal(s, e));
    }
    return 0;
}
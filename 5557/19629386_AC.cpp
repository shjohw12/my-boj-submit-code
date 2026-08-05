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
const int nsize = 101;

int n, ans;
int A[nsize];
ll dp[nsize][21];

ll f(int idx, int val) {
    if (val < 0 || val > 20) return 0;
    if (idx == n-2) {
        if (val == ans) return 1;
        return 0;
    }
    if (dp[idx][val] >= 0) return dp[idx][val];
    return dp[idx][val] = f(idx + 1, val + A[idx+1]) + f(idx + 1, val - A[idx+1]);
}

int main() {
    scanf("%d", &n);
    for (int i = 0; i < n-1; i++) {
        scanf(" %d", A+i);
    }
    scanf(" %d", &ans);
    memset(dp, -1, sizeof(dp));
    printf("%lld", f(0, A[0]));
    return 0;
}
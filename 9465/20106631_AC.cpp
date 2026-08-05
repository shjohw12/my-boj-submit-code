#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e5+5;

int n;
int A[nmax][2];
int dp[nmax][2][2];

int f(int idx, bool down, bool exist, int val) {
    if (idx >= n) return val;
    if (dp[idx][down][exist] >= 0) return val + dp[idx][down][exist];
    int ret;
    if (exist) {
        if (!down) ret = max(f(idx + 1, true, false, val + A[idx][down]),
        f(idx, true, true, val));
        else ret = max(f(idx + 1, false, false, val + A[idx][down]),
        f(idx + 1, false, true, val));
    }
    else {
        if (!down) ret = max(f(idx + 1, true, false, val + A[idx][down]),
        f(idx + 1, false, true, val));
        else ret = max(f(idx + 1, false, false, val + A[idx][down]),
        f(idx + 1, false, true, val));
    }
    return (dp[idx][down][exist] = ret - val) + val;
}

int main() {
    int TC;
    scanf("%d", &TC);
    for (int tc = 1; tc <= TC; tc++) {
        scanf("%d", &n);
        for (int i = 0; i < n; i++) scanf("%d", &A[i][0]);
        for (int i = 0; i < n; i++) {
            scanf("%d", &A[i][1]);
            memset(dp[i], -1, sizeof(int)*4);
        }
        printf("%d\n", f(0, false, true, 0));
    }
    return 0;
}
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int n;
int A[2000];
ll dp[2000][2000];

ll f(int idx, int validx, ll sum) {
    if (idx == n) return sum;
    if (dp[idx][validx] >= 0) return sum + dp[idx][validx];
    ll val = A[validx];
    ll cur = A[idx];
    if (cur <= val) return (dp[idx][validx] = f(idx + 1, validx, sum + val - cur) - sum) + sum;
    ll r1 = f(idx + 1, idx, sum);
    ll r2 = f(idx + 1, validx, sum + cur - val);
    if (r2 < r1) r1 = r2;
    return (dp[idx][validx] = r1 - sum) + sum;
}

int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        int t;
        scanf(" %d", &t);
        A[i] = t;
    }
    memset(dp, -1, sizeof(dp));
    ll r1 = f(0, 0, 0);
    memset(dp, -1, sizeof(dp));
    reverse(A, A+n);
    ll r2 = f(0, 0, 0);
    printf("%lld", (r1 < r2) ? r1 : r2);
    return 0;
}
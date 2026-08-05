#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e3+5;

int n, m;
int A[nmax];
int dp[nmax][nmax];

int f(int i, int col, int val) {
    if (i == n) return val;
    if (dp[i][col] >= 0) return val + dp[i][col];
    int ret;
    if (!col) ret = f(i+1, A[i]+1, val);
    else {
        if (A[i] > m-col) ret = f(i, 0, val + (m-col+1)*(m-col+1));
        else {
            ret = min(f(i, 0, val + (m-col+1)*(m-col+1)),
            f(i+1, col+A[i]+1, val));
        }
    }
    return (dp[i][col] = ret - val) + val;
}

int main() {
    scanf("%d%d", &n,&m);
    for (int i = 0; i < n; i++) scanf("%d", A+i);
    memset(dp, -1, sizeof(dp));
    printf("%d\n", f(0, 0, 0));
    return 0;
}
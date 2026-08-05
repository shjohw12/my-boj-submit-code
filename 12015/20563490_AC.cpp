#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e6+5;

int A[nmax];
int dp[nmax];
int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        int a;
        scanf("%d", &a);
        A[i] = a;
        dp[i] = nmax;
    }
    dp[0] = 0;
    dp[1] = A[0];
    int right = 1;
    for (int i = 1; i < n; i++) {
        int p = lower_bound(dp+1, dp+right+1, A[i]) - dp;
        dp[p] = min(dp[p], A[i]);
        if (right + 1 == p) right++;
    }
    printf("%d", right);
    return 0;
}
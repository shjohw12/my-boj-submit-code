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

int A[nmax];
int dp[nmax];
int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", A+i);
    int res = dp[0] = A[0];
    for (int i = 1; i < n; i++) {
        dp[i] = (dp[i-1] > 0) ? dp[i-1] + A[i] : A[i];
        res = max(res, dp[i]);
    }
    printf("%d", res);
    return 0;
}
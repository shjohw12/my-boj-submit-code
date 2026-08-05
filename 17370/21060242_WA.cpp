#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

int dp[25];
int main() {
    int n;
    scanf("%d", &n);
    dp[5] = 2;
    dp[6] = 2;
    for (int i=7; i<=n; i++) {
        dp[i] = dp[i-1]*2;
        if (i >= 10 && (!(i & 1))) dp[i] -= i-6;
    }
    printf("%d\n", dp[n]);
    return 0;
}
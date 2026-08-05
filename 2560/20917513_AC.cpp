#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e6+5;
const int R = 1e3;

int dp[N];
int main() {
    int a,b,d,n;
    scanf("%d%d%d%d",&a,&b,&d,&n);
    dp[0] = 1;
    for (int i=1; i<=n; i++) {
        int aa = i-a >= 0 ? dp[i-a] : 0, bb = i-b >= 0 ? dp[i-b] : 0;
        dp[i] = ((dp[i-1] + aa) % R - bb) % R;
        if (dp[i] < 0) dp[i] += R;
    }
    printf("%d\n", (dp[n]-dp[n-d] < 0) ? dp[n]-dp[n-d]+R : dp[n]-dp[n-d]);
    return 0;
}
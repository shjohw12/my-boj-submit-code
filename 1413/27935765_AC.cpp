#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int fact[25];
int dp[25][25];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    fact[0] = 1;
    for (int i=1; i<=20; i++) fact[i] = fact[i-1]*i;
    int n,m; cin>>n>>m;
    dp[1][1] = 1;
    for (int i=2; i<=n; i++) {
        for (int j=1; j<=i; j++) {
            dp[i][j] = dp[i-1][j-1] + (i-1)*dp[i-1][j];
        }
    }
    int p = accumulate(dp[n]+1, dp[n]+m+1, 0LL);
    int q = fact[n];
    int g = gcd(p,q);
    cout<<p/g<<'/'<<q/g<<'\n';
    return 0;
}
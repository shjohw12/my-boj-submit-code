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

int comb[25][25];
int fact[25];
int dp[25][25][25];
int dp2[25][25];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    comb[0][0] = 1;
    for (int i=1; i<=20; i++) {
        comb[i][0] = 1;
        for (int j=1; j<=i; j++) comb[i][j] = comb[i-1][j-1] + comb[i-1][j];
    }
    fact[0] = 1;
    for (int i=1; i<=20; i++) fact[i] = fact[i-1]*i;
    int n,m; cin>>n>>m;
    dp[1][1][1] = dp2[1][1] = 1;
    for (int i=2; i<=n; i++) {
        for (int j=1; j<=i; j++) {
            dp[i][j][1] = dp2[i][j] = fact[i-1];
            for (int k=1; k<=i-j+1; k++) {
                dp[i][j][k] += comb[i][k]*fact[k-1]*dp2[i-k][j-1];
                dp2[i][j] += comb[i][k]*fact[k-1]*dp2[i-k][j-1];
            }
        }
    }
    int p=0, q=1;
    for (int i=1; i<=m; i++) p += dp2[n][i];
    for (int i=1; i<=n; i++) q=q*i;
    int g = gcd(p,q);
    p/=g; q/=g;
    cout<<p<<'/'<<q<<'\n';
    return 0;
}
#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
#include<bits/stdc++.h>
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int mod = 100999;

int dp[2020][2020];
int res[2020];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    dp[1][1] = 1;
    res[1] = 1;
    for (int i=2; i<=2000; i++) {
        dp[i][i] = 1;
        res[i] = 1;
        for (int j=1; j<=i/2; j++) {
            for (int k=j+1; k<=i-j; k++) {
                dp[i][j] = (dp[i][j]+dp[i-j][k])%mod;
            }
            res[i]=(res[i]+dp[i][j])%mod;
        }
    }
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int n; cin>>n; cout<<res[n]<<'\n';
    }
    return 0;
}
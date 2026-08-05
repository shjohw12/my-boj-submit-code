#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int mod = 1e9+7;



signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    if (n==1) {
        cout<<0<<'\n';
        return 0;
    }
    int dp[2][8];
    dp[0][0] = dp[0][1] = dp[0][2] = 1;
    dp[0][3] = dp[0][4] = dp[0][5] = dp[0][6] = dp[0][7] = 0;
    for (int i=3; i<=n; i++) {
        dp[1][1] = dp[1][2] = dp[1][0] = ( (dp[0][0]+dp[0][3])%mod + dp[0][6] )%mod;
        dp[1][3] = ( (dp[0][1]+dp[0][4])%mod + dp[0][7] )%mod;
        dp[1][5] = dp[1][4] = dp[0][1];
        dp[1][6] = (dp[0][2]+dp[0][5])%mod;
        dp[1][7] = dp[0][2];
        for (int j=0; j<8; j++) dp[0][j] = dp[1][j];
    }
    int x = 0;
    for (int j=0; j<8; j++) x = (x+dp[0][j])%mod;
    dp[0][0] = dp[0][1] = 1;
    dp[0][2] = dp[0][3] = 0;
    for (int i=3; i<=n; i++) {
        dp[1][1] = dp[1][0] = (dp[0][0]+dp[0][2])%mod;
        dp[1][2] = (dp[0][1]+dp[0][3])%mod;
        dp[1][3] = dp[0][1];
        for (int j=0; j<4; j++) dp[0][j] = dp[1][j];
    }
    int y = 0;
    for (int j=0; j<4; j++) y = (y+dp[0][j])%mod;
    cout<<( (x-y)%mod+mod )%mod<<'\n';
    return 0;
}
#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int mod = 1e9+7;

int dp[10010][7][7];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    for (int i=1; i<10; i++) dp[1][i%7][i%7] += 1;
    for (int i=1; i<10000; i++) {
        for (int j=0; j<7; j++) {
            for (int k=0; k<7; k++) {
                for (int it=0; it<10; it++) {
                    int ii=i+1, jj=(j+it)%7, kk=k*it%7;
                    dp[ii][jj][kk] += dp[i][j][k];
                    if (dp[ii][jj][kk] >= mod) dp[ii][jj][kk] -= mod;
                }
            }
        }
    }
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int n; cin>>n;
        cout<<dp[n][0][0]<<'\n';
    }
    return 0;
}
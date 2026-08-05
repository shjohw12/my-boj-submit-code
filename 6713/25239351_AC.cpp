#include<bits/stdc++.h>
#define int long long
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

int dp[15][105][105];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    for (int i=1; i<=100; i++) {
        for (int j=i; j<=100; j++) {
            dp[1][i][j] = (i+j)*(j-i+1)/2;
        }
    }
    for (int it=2; it<=10; it++) {
        for (int i=1; i<=100; i++) dp[it][i][i] = i;
        for (int i=2; i<=100; i++) {
            for (int j=1; j+i-1<=100; j++) {
                dp[it][j][j+i-1] = dp[it-1][j][j+i-1];
                for (int k=j; k<=j+i-1; k++) {
                    dp[it][j][j+i-1] = min(dp[it][j][j+i-1], max(dp[it-1][j][k-1], dp[it][k+1][j+i-1])+k);
                }
            }
        }
    }
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int a,b; cin>>a>>b;
        cout<<dp[a][1][b]<<'\n';
    }
    return 0;
}
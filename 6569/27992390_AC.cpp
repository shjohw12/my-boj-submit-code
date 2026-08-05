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

int dp[15][15][1<<12];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int h,w;
    while (1) {
        cin>>h>>w;
        if (h==0) break;
        if (h*w%2) {
            cout<<0<<'\n';
            continue;
        }
        memset(dp, 0, sizeof dp);
        for (int msk=0; msk<1<<(w+1); msk++) {
            dp[h+1][1][msk] = 1;
        }
        for (int i=h; i; i--) {
            for (int j=w; j; j--) {
                for (int msk=0; msk<1<<(w+1); msk++) {
                    if (msk & 1) {
                        if (j==w) dp[i][j][msk] = dp[i+1][1][msk>>1];
                        else dp[i][j][msk] = dp[i][j+1][msk>>1];
                    }
                    else {
                        if (i!=h && ~msk & (1<<w)) {
                            if (j==w) dp[i][j][msk] += dp[i+1][1][(msk^(1<<w))>>1];
                            else dp[i][j][msk] += dp[i][j+1][(msk^(1<<w))>>1];
                        }
                        if (j!=w && ~msk & 2) {
                            dp[i][j][msk] += dp[i][j+1][(msk^2)>>1];
                        }
                    }
                }
            }
        }
        cout<<dp[1][1][0]<<'\n';
    }
    return 0;
}
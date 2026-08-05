#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

const int dart[] = {20,1,18,4,13,6,10,15,2,17,3,19,7,16,8,11,14,9,12,5,20,1,18,4};

using ld = long double;

ld dp[505][505][2];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(15);

    for (int i=1; i<=20; i++) {
        for (int j=1; j<=20; j++) {
            dp[i][j][0] = 19 / ld(22);
            dp[i][j][1] = 10 / ld(11);
        }
    }

    for (int i=1; i<=501; i++) {
        for (int j=1; j<=501; j++) {
            if (i <= 20 && j <= 20) continue;
            if (i <= 20) {
                ld mx = 0;
                for (int k=0; k<20; k++) {
                    mx = max(mx, (dp[i][ j - dart[(k+19)%20] ][0] + dp[i][ j - dart[k] ][0] + dp[i][ j - dart[(k+1)%20] ][0]) / ld(3));
                }
                dp[i][j][1] = mx;
                dp[i][j][0] = (19 / ld(20)) * dp[i][j][1];
            }
            else if (j <= 20) {
                for (int k=0; k<20; k++) {
                    dp[i][j][0] += dp[i - dart[k]][j][1];
                }
                dp[i][j][0] /= ld(20);
                dp[i][j][1] = (1 / ld(3)) + (2 / ld(3)) * dp[i][j][0];
            }
            else {
                ld mx = 0;
                for (int k=0; k<20; k++) {
                    mx = max(mx, (dp[i][ j - dart[(k+19)%20] ][0] + dp[i][ j - dart[k] ][0] + dp[i][ j - dart[(k+1)%20] ][0]) / ld(3));
                }
                dp[i][j][1] = mx;

                for (int k=0; k<20; k++) {
                    dp[i][j][0] += dp[i - dart[k]][j][1];
                }
                dp[i][j][0] /= ld(20);
            }
        }

    }


    while (1) {
        int n; cin>>n;
        if (n == 0) break;

        cout<<1 - dp[n][n][0]<<' '<<dp[n][n][1]<<'\n';
    }


    return 0;
}
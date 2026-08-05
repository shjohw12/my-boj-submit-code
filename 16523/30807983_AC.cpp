#include<bits/stdc++.h>
using namespace std;
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

#define double long double

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin>>n;
    vector<pi> A(n+5);

    for (int i=1; i<=n; i++) {
        cin>>A[i].first>>A[i].second;
    }

    vector<vector<double>> dp(125, vector<double>(10));

    for (int i=n; i; i--) {
        vector<vector<double>> dp_nxt(125, vector<double>(10, 1e18));

        for (int j=119; j>=0; j--) {
            for (int k=0; k<6; k++) {
                if (j < 119) dp_nxt[j][k] = dp_nxt[j+1][k];

                double a = A[i].second;
                if (k == 1) a *= 0.5;
                else if (k >= 2) a *= 0.25;

                if (j + A[i].first < 120 && k < 5) {
                    dp_nxt[j][k] = min(dp_nxt[j][k], a + dp[j + A[i].first][k+1]);
                }

                dp_nxt[j][k] = min(dp_nxt[j][k], a + dp[0][0]);

                if (j + A[i].first < 120) {
                    dp_nxt[j][k] = min(dp_nxt[j][k], A[i].second + dp[j + A[i].first][1]);
                }
            }
        }

        swap(dp, dp_nxt);
    }

    cout<<fixed<<setprecision(2);
    cout<<dp[0][0]<<'\n';

    return 0;
}
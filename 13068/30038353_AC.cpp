#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

struct node {
    double a,l,p;
};

double dp[105][105];
node game[105];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(2);

    while (1) {
        int n,k,x0; cin>>n>>k>>x0;
        if (n == 0) break;

        for (int i=1; i<=n; i++) {
            cin>>game[i].a>>game[i].l>>game[i].p;
            game[i].l /= 100;
            game[i].p /= 100;
        }

        sort(game+1, game+n+1, [](node &lhs, node &rhs) {
            double A = 1 - lhs.l + lhs.l * lhs.p;
            double B = lhs.a * lhs.p;

            double C = 1 - rhs.l + rhs.l * rhs.p;
            double D = rhs.a * rhs.p;

            return B*C + D > A*D + B;
        });

        memset(dp, 0, sizeof(dp));

        for (int i=0; i<=n; i++) dp[i][0] = x0;

        for (int i=1; i<=n; i++) {
            for (int j=1; j<=k; j++) {
                dp[i][j] = max(dp[i-1][j], dp[i-1][j-1] * (1 - game[i].l + game[i].l * game[i].p) + game[i].a * game[i].p);
            }
        }

        cout<<dp[n][k]<<'\n';
    }



    return 0;
}
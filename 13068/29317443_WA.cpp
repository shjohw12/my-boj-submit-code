#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

struct node {
    int a,l,p;
};

long double dp[105][105];
node G[105];

using lll = __int128_t;

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(2);

    while (1) {
        int n,k,x0; cin>>n>>k>>x0;
        if (n == 0) break;

        for (int i=1; i<=n; i++) {
            cin>>G[i].a>>G[i].l>>G[i].p;
        }

        sort(G+1, G+n+1, [](node &n1, node &n2) {
            int A1 = 10000 - 100*n1.l + n1.l*n1.p;
            int B1 = 100*n1.a*n1.p;

            int A2 = 10000 - 100*n2.l + n2.l*n2.p;
            int B2 = 100*n2.a*n2.p;

            return lll(A2)*B1 + B2 > lll(A1)*B2 + B1;
        });

        memset(dp, 0, sizeof dp);

        for (int j=0; j<=n; j++) dp[0][j] = x0;

        auto f = [](long double a, long double p, long double l, long double x) {
            return ( (10000-100*l+l*p)*x + 100*p*a ) / (long double) (10000);
        };

        for (int i=1; i<=k; i++) {
            for (int j=i; j<=n; j++) {
                int a = G[j].a, p = G[j].p, l = G[j].l;
                dp[i][j] = max(dp[i][j-1], f(a,p,l,dp[i-1][j-1]));
            }
        }

        cout<<dp[k][n]<<'\n';
    }

    return 0;
}
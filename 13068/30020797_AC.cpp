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
    int a;
    long double p,l;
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
            G[i].l /= 100;
            G[i].p /= 100;
        }

        sort(G+1, G+n+1, [](node &n1, node &n2) {
            return n1.a * n1.p / (n1.l * (1 - n1.p)) < n2.a * n2.p / (n2.l * (1 - n2.p));
        });

        memset(dp, 0, sizeof dp);

        for (int i=0; i<=n; i++) dp[i][0] = x0;

        auto f = [](long double a, long double p, long double l, long double x) {
            return p*(x + a) + (1-p)*(1-l) * x;
        };

        for (int i=1; i<=n; i++) {
            long double a = G[i].a, p = G[i].p, l = G[i].l;
            for (int j=1; j<=i; j++) {
                dp[i][j] = max(dp[i-1][j], f(a,p,l,dp[i-1][j-1]));
            }
        }

        cout<<dp[n][k]<<'\n';
    }

    return 0;
}
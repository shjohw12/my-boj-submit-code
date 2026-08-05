#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int dist[105][105];
vector<pi> adj[105];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m,k,q; cin>>n>>m>>k>>q;
    memset(dist, 0x3f, sizeof(dist));
    while (m--) {
        int a,b,d; cin>>a>>b>>d;
        dist[a][b] = min(dist[a][b], d);
    }
    for (int i=1; i<=n; i++) dist[i][i] = 0;

    for (int inter=1; inter<=n; inter++) {
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=n; j++) {
                dist[i][j] = min(dist[i][j], dist[i][inter] + dist[inter][j]);
            }
        }
    }


    int res = 0, sum = 0;

    while (q--) {
        int a,b; cin>>a>>b;
        int d = inf;
        for (int i=1; i<=k; i++) {
            d = min(d, dist[a][i] + dist[i][b]);
        }
        if (d != inf) {
            ++res;
            sum += d;
        }
    }

    cout<<res<<'\n'<<sum<<'\n';

    return 0;
}
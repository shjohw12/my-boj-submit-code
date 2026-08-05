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
using pp = pair<int, pii>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int dx[] = {-1, 0, 1, 0};
const int dy[] = {0, -1, 0, 1};

vector<pii> adj[505][505];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    char A[505][505];
    int n,m; cin>>n>>m;
    for (int i=1; i<=n; i++) cin>>(A[i]+1);
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            if (A[i][j]=='0') continue;
            int d = A[i][j]-'0';
            for (int k=0; k<4; k++) {
                int ii = i+dx[k]*d, jj = j+dy[k]*d;
                if (ii<1 || ii>n || jj<1 || jj>m) continue;
                adj[i][j].pb(mp(ii, jj));
            }
        }
    }
    int dist[505][505];
    memset(dist, 0x3f, sizeof(dist));
    priority_queue<pp, vector<pp>, greater<pp> > pq;
    dist[1][1] = 0;
    pq.push(mp(0, mp(1, 1)));
    while (zmrl(pq)) {
        pp cur = pq.top(); pq.pop();
        int d = cur.fi, x = cur.se.fi, y = cur.se.se;
        if (dist[x][y] != d) continue;
        for (auto &nxt : adj[x][y]) {
            if (dist[nxt.fi][nxt.se] > dist[x][y] + 1) {
                dist[nxt.fi][nxt.se] = dist[x][y]+1;
                pq.push(mp(dist[nxt.fi][nxt.se], mp(nxt.fi, nxt.se)));
            }
        }
    }
    if (dist[n][m]==inf) {
        cout<<"IMPOSSIBLE"<<'\n';
        return 0;
    }
    cout<<dist[n][m]<<'\n';
    return 0;
}
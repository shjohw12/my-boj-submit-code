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
const int dx[] = {-2, -2, -1, -1, 1, 1, 2, 2};
const int dy[] = {-1, 1, -2, 2, -2, 2, -1, 1};

vector<int> adj[250250];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    for (int i=0; i<n; i++) {
        for (int j=0; j<n; j++) {
            int st = i*n+j;
            for (int k=0; k<8; k++) {
                int ii = i+dx[k], jj = j+dy[k];
                if (ii<0 || ii>=n || jj<0 || jj>=n) continue;
                adj[st].pb(ii*n+jj);
            }
        }
    }
    int x,y; cin>>x>>y;
    --x; --y;
    int idx = x*n+y;
    int dist[250250];
    memset(dist, 0x3f, sizeof(dist));
    queue<int> q;
    dist[idx] = 0;
    q.push(idx);
    while (zmrl(q)) {
        int cur = q.front(); q.pop();
        for (auto &nxt : adj[cur]) {
            if (dist[nxt] > dist[cur]+1) {
                dist[nxt] = dist[cur]+1;
                q.push(nxt);
            }
        }
    }
    while (m--) {
        int a,b; cin>>a>>b;
        --a; --b;
        cout<<dist[a*n+b]<<' ';
    }
    cout<<'\n';
    return 0;
}
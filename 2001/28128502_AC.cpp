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

// i번 위치의 보석
int Idx[105];
vector<pi> adj[105];
bool visited[105][1<<15];

void dfs(int cur, int bit) {
    visited[cur][bit] = 1;
    if (~Idx[cur]) {
        // 보석 번호
        int idx = Idx[cur];
        if (!((bit>>idx) & 1) && !visited[cur][bit^(1<<idx)]) {
            dfs(cur, bit^(1<<idx));
        }
    }
    for (auto &[nxt, lim] : adj[cur]) {
        if (lim < __builtin_popcount(bit)) continue;
        if (visited[nxt][bit]) continue;
        dfs(nxt, bit);
    }
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m,k; cin>>n>>m>>k;

    memset(Idx, -1, sizeof Idx);

    for (int i=0; i<k; i++) {
        int a; cin>>a;
        Idx[a] = i;
    }

    for (int tt=m; tt; tt--) {
        int a,b,c; cin>>a>>b>>c;
        adj[a].pb(pi(b,c));
        adj[b].pb(pi(a,c));
    }

    dfs(1, 0);

    int res = 0;

    for (int msk=1; msk<1<<k; msk++) {
        if (visited[1][msk]) {
            res = max(res, int(__builtin_popcount(msk)));
        }
    }

    cout<<res<<'\n';
    return 0;
}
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

vector<pi> adj[100100];
int dist[100100];
int lv[100100];
int par[20][100100];

void dfs(int cur) {
    for (auto &[nxt, w] : adj[cur]) {
        if (nxt == par[0][cur]) continue;
        par[0][nxt] = cur;
        lv[nxt] = lv[cur] + 1;
        dist[nxt] = dist[cur] + w;
        dfs(nxt);
    }
}

int lca(int a, int b) {
    if (lv[b] > lv[a]) swap(a,b);

    for (int i=19; ~i; i--) {
        if (lv[par[i][a]] >= lv[b]) {
            a = par[i][a];
        }
    }

    assert(lv[a] == lv[b]);

    for (int i=19; ~i; i--) {
        if (par[i][a] != par[i][b]) {
            a = par[i][a];
            b = par[i][b];
        }
    }

    return par[0][a];
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<n; i++) {
        int a,b,w; cin>>a>>b>>w;
        adj[a].push_back(pi(b,w));
        adj[b].push_back(pi(a,w));
    }

    dfs(1);

    for (int i=1; i<=19; i++) {
        for (int j=1; j<=n; j++) {
            par[i][j] = par[i-1][par[i-1][j]];
        }
    }

    int q; cin>>q;
    while (q--) {
        int type,a,b; cin>>type>>a>>b;
        int ret = lca(a,b);
        if (type == 1) {
            cout<<dist[b] + dist[a] - dist[ret]*2<<'\n';
        }
        else {
            int k; cin>>k; --k;
            if (lv[a] - lv[ret] >= k) {
                while (k) {
                    a = par[__builtin_ctz(k)][a];
                    k ^= k&-k;
                }
                cout<<a<<'\n';
            }
            else {
                k = lv[b] - lv[ret] - ( k - lv[a] + lv[ret] );
                while (k) {
                    b = par[__builtin_ctz(k)][b];
                    k ^= k&-k;
                }
                cout<<b<<'\n';
            }
        }
    }


    return 0;
}
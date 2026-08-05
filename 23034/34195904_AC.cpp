#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



vector<pi> adj[1010];
int par[1010];
int mx[1010][1010];

int Find(int x) {
    return par[x] == -1 ? x : par[x] = Find(par[x]);
}

void dfs(int cur, int p, int root, int d) {
    mx[root][cur] = d;

    for (auto [w, nxt] : adj[cur]) {
        if (nxt == p) {
            continue;
        }
        dfs(nxt, cur, root, max(d, w));
    }
}



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n, m; cin >> n >> m;
    using ti = tuple<int, int, int>;
    vector<ti> edge(m);
    for (auto &[c, a, b] : edge) {
        cin >> a >> b >> c;
    }

    sort(all(edge));

    memset(par, -1, sizeof(par));

    int mn = 0;

    for (auto [c, a, b] : edge) {
        int f = Find(a), g = Find(b);
        if (f != g) {
            mn += c;
            par[f] = g;
            adj[a].push_back(pi(c, b));
            adj[b].push_back(pi(c, a));
        }
    }

    for (int i = 1; i <= n; i++) {
        dfs(i, -1, i, 0);
    }

    int Q; cin >> Q;
    while (Q--) {
        int x, y; cin >> x >> y;
        cout << mn - mx[x][y] << '\n';
    }




    return 0;
}
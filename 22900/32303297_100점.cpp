#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


pi edge[300300];
int dp[300300][2];
vector<pi> adj[300300];


int dfs(int x, bool y) {
    int &ret = dp[x][y];
    if (~ret) return ret;

    auto [a, b] = edge[x];
    if (y) swap(a, b);

    for (auto [nxt, num] : adj[b]) {
        if (nxt == a) continue;
        if (!dfs(num, edge[num].first != b)) return ret = 1;
    }

    return ret = 0;
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;
    for (int i = 1; i < n; i++) {
        int x, y, a; cin >> x >> y >> a;
        edge[i] = pi(x, y);
        adj[x].push_back(pi(y, i));
        adj[y].push_back(pi(x, i));
    }

    memset(dp, -1, sizeof(dp));

    for (int i = 1; i <= n; i++) {
        bool ok = 0;
        for (auto [nxt, num] : adj[i]) {
            if (!dfs(num, edge[num].first != i)) {
                ok = 1;
                break;
            }
        }
        cout << (ok ? "Zeze" : "Portuga") << '\n';
    }


    return 0;
}
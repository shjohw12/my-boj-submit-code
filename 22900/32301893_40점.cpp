#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


vector<int> adj[300300];

int dfs(int cur, int p = -1) {
    for (auto nxt : adj[cur]) {
        if (nxt == p) continue;
        if (dfs(nxt, cur) == 0) return 1;
    }
    return 0;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin >> n;
    for (int i = 1; i < n; i++) {
        int x, y, a; cin >> x >> y >> a;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    for (int i = 1; i <= n; i++) {
        cout << (dfs(i) ? "Zeze" : "Portuga") << '\n';
    }

    return 0;
}
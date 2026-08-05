#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
 
 
 
 
 
 
 
signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
 
 
    int n; cin >> n;
    vector<vector<int>> adj(n);
    for (int i = 1; i < n; i++) {
        int a, b; cin >> a >> b;
        --a, --b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
 
    vector<vector<int>> par(20, vector<int>(n, -1));
    vector<int> lv(n);
 
    function<void(int)> dfs = [&](int cur) {
        for (auto nxt : adj[cur]) {
            if (nxt == par[0][cur]) {
                continue;
            }
            par[0][nxt] = cur;
            lv[nxt] = lv[cur] + 1;
            dfs(nxt);
        }
    };
 
    dfs(0);
 
    for (int i = 1; i < 20; i++) {
        for (int j = 0; j < n; j++) {
            if (par[i - 1][j] != -1) {
                par[i][j] = par[i - 1][par[i - 1][j]];
            }
            else {
                par[i][j] = -1;
            }
        }
    }
 
    auto getlca = [&](int x, int y) -> int {
        if (lv[x] < lv[y]) {
            swap(x, y);
        }
        int d = lv[x] - lv[y];
        for (int i = 19; i >= 0; i--) {
            if (d & (1 << i)) {
                x = par[i][x];
            }
        }
 
        if (x == y) {
            return x;
        }
 
        for (int i = 19; i >= 0; i--) {
            if (par[i][x] != par[i][y]) {
                x = par[i][x], y = par[i][y];
            }
        }
 
        return par[0][x];
    };
 
 
    int Q; cin >> Q;
 
    while (Q--) {
        int t; cin >> t;
        int a, b, k; cin >> a >> b >> k;
        --a, --b, --k;
 
        if (lv[a] < lv[b]) {
            swap(a, b);
        }
 
        if (t == 2) {
            int l; cin >> l;
            --l;
            if (lv[k] < lv[l]) {
                swap(k, l);
            }
        }
 
        int lca = getlca(a, b);
 
        if (lca == b) {
            if (t == 2 && k == b) {
                cout << "YES" << '\n';
                continue;
            }
 
            if (getlca(a, k) == k && getlca(k, b) == b) {
                cout << "NO" << '\n';
            }
            else {
                cout << "YES" << '\n';
            }
 
        }
        else {
 
            if (t == 2 && k == lca) {
                cout << "YES" << '\n';
                continue;
            }
 
            int l1 = getlca(a, k);
            int l2 = getlca(b, k);
 
            if ((l1 == k && l2 == lca) || (l2 == k && l1 == lca)) {
                cout << "NO" << '\n';
            }
            else {
                cout << "YES" << '\n';
            }
        }
 
    }
 
 
 
 
 
 
 
    return 0;
}

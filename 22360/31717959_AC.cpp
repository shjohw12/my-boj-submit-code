#include<bits/stdc++.h>
// #define int ll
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
    string s; cin >> s;

    vector<vector<int>> adj(n);

    for (int i = 1; i < n; i++) {
        int a, b; cin >> a >> b;
        --a, --b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<map<pi, int>> ma(n);

    vector<int> par(n, -1);

    function<int(int)> Find = [&](int x) {
        return par[x] == -1 ? x : par[x] = Find(par[x]);
    };

    ll res = 0;

    function<void(int, int, int, int, int)> dfs = [&](int cur, int C, int P, int U, int p) {
        pi x = pi(2 * U - C, 2 * P - C);

        if (s[cur] == 'C') ++C;
        else if (s[cur] == 'P') ++P;
        else if (s[cur] == 'U') ++U;
        else throw;

        pi y = pi(2 * U - C, 2 * P - C);
        y.first -= x.first, y.second -= x.second;

        for (auto nxt : adj[cur]) {
            if (nxt == p) continue;
            dfs(nxt, C, P, U, cur);

            int f = Find(cur);
            int g = Find(nxt);

            auto it = ma[g].find(x);
            if (it != ma[g].end()) {
                res += it->second;
            }
            if (sz(ma[f]) > sz(ma[g])) swap(f, g);
            for (auto [i, j] : ma[f]) {
                it = ma[g].find(pi(2 * x.first + y.first - i.first, 2 * x.second + y.second - i.second));
                if (it != ma[g].end()) {
                    res += it->second * ll(j);
                }
            }
            for (auto [i, j] : ma[f]) {
                ma[g][i] += j;
            }
            par[f] = g;
        }

        y.first += x.first, y.second += x.second;

        ++ma[Find(cur)][y];
    };

    dfs(0, 0, 0, 0, -1);

    cout << res << '\n';


    return 0;
}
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
    ios::sync_with_stdio(0);
    cin.tie(0);


    for (int tc = 1;; tc++) {

        int n; cin >> n;
        if (n == 0) {
            break;
        }
        cout << "Case " << tc << ": ";
        vector<pi> edge(n);
        n = 0;
        for (auto &[i, j] : edge) {
            cin >> i >> j;
            n = max(n, i);
            n = max(n, j);
            --i, --j;
        }

        vector<vector<int>> adj(n);
        for (auto [i, j] : edge) {
            adj[i].push_back(j);
            adj[j].push_back(i);
        }


        vector<int> in(n), low(n), last(n);
        vector<bool> vis(n), cut(n);

        function<void(int, int)> dfs = [&](int cur, int p) {
            low[cur] = in[cur];
            int chd = 0;
            for (auto nxt : adj[cur]) {
                if (in[nxt] && nxt != p) {
                    low[cur] = min(low[cur], in[nxt]);
                }
                else if (in[nxt] == 0) {
                    ++chd;
                    in[nxt] = in[cur] + 1;
                    dfs(nxt, cur);
                    low[cur] = min(low[cur], low[nxt]);
                    if (in[cur] <= low[nxt]) {
                        cut[cur] = true;
                    }
                }
            }
            if (p == -1 && chd >= 2) {
                cut[cur] = true;
            }
        };

        in[0] = 1; dfs(0, -1);



        int id = 0, cnt = 0, cutcnt = 0;

        function<void(int)> solve = [&](int cur) {
            vis[cur] = true; ++cnt;
            for (auto nxt : adj[cur]) {
                if (cut[nxt]) {
                    if (last[nxt] != id) {
                        ++cutcnt;
                    }
                    last[nxt] = id;
                }
                else if (vis[nxt] == false) {
                    solve(nxt);
                }
            }
        };

        int res1 = 0, res2 = 1;

        for (int i = 0; i < n; i++) {
            if (cut[i] == false && vis[i] == false) {
                ++id;
                cutcnt = cnt = 0;
                solve(i);
                if (cutcnt == 1) {
                    ++res1, res2 *= cnt;
                }
            }
        }

        if (res1 == 0) {
            cout << 2 << ' ' << n * (n - 1) / 2 << '\n';
        }
        else {
            cout << res1 << ' ' << res2 << '\n';
        }




    }






    return 0;
}
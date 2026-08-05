#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;




struct CentroidDecomposition {
    vector<vector<pi>> tree;
    vector<vector<int>> CentTree; // result of Centroid Tree
    vector<bool> vis;
    vector<int> sub; // size of subtree


    int tot;

    int k;

    vector<int> dp;
    vector<pi> v;

    int res = inf;

    CentroidDecomposition(int N) {
        CentTree.resize(N + 5);
        tree.resize(N + 5);
        vis.resize(N + 5);
        sub.resize(N + 5);
        dp.resize(1001001, inf);
    }
    void get_sz(int cur, int prev) {
        sub[cur] = 1;
        for (int i = 0; i < tree[cur].size(); i++) {
            auto [nxt, w] = tree[cur][i];
            if (!vis[nxt] && nxt != prev) {
                get_sz(nxt, cur);
                sub[cur] += sub[nxt];
            }
        }
    }
    int get_cen(int cur, int prev) {
        for (int i = 0; i < tree[cur].size(); i++) {
            auto [nxt, w] = tree[cur][i];
            if (!vis[nxt] && nxt != prev && sub[nxt] > tot / 2)
                return get_cen(nxt, cur);
        }
        return cur;
    }
    int decomp(int cur, int prev) {
        get_sz(cur, prev);
        tot = sub[cur];
        int cen = get_cen(cur, prev);
        vis[cen] = true;
        for (int i = 0; i < tree[cen].size(); i++) {
            auto [nxt, w] = tree[cen][i];
            int nxtcen;
            if (!vis[nxt] && nxt != prev) {
                nxtcen = decomp(nxt, cen);
                CentTree[cen].push_back(nxtcen);
                CentTree[nxtcen].push_back(cen);
            }
        }
        return cen;
    }



    void solve(int cur, int p, int len, int dep) {
        if (len > k) {
            return;
        }

        res = min(res, dp[k - len] + dep);
        v.emplace_back(len, dep);

        for (auto [w, nxt] : tree[cur]) {
            if (nxt == p || vis[nxt]) {
                continue;
            }

            solve(nxt, cur, len + w, dep + 1);
        }

    }


    void dfs(int cur) {
        dp[0] = 0;

        vector<int> u;

        for (auto [nxt, w] : tree[cur]) {
            if (vis[nxt]) {
                continue;
            }
            solve(nxt, cur, w, 1);
            for (auto [x, y] : v) {
                dp[x] = min(dp[x], y);
                u.push_back(x);
            }
            v.clear();
        }

        for (auto i : u) {
            dp[i] = inf;
        }


        vis[cur] = true;

        for (auto nxt : CentTree[cur]) {
            if (vis[nxt]) {
                continue;
            }
            dfs(nxt);
        }

    }




};



signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);



    int n, k; cin >> n >> k;

    CentroidDecomposition cent(n);
    cent.k = k;

    for (int i = 1; i < n; i++) {
        int a, b, c; cin >> a >> b >> c;
        cent.tree[a].emplace_back(b, c);
        cent.tree[b].emplace_back(a, c);
    }

    int root = cent.decomp(0, -1);

    fill(all(cent.vis), false);

    cent.dfs(root);

    int res = cent.res;
    if (res == inf) {
        res = -1;
    }

    cout << res << '\n';







    return 0;
}
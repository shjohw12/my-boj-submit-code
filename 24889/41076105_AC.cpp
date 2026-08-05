// #pragma GCC optimize("Ofast")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
// #include<ext/rope>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
ostream &operator<<(ostream &os, pair<auto, auto> p) {
    return os << '(' << p.first << ' ' << p.second << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ' ' << get<3>(t) << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ' ' << get<3>(t) << ' ' << get<4>(t) << ')';
}
template<typename C, typename T = typename enable_if<!is_same<C, string>::value, typename C::value_type>::type>
ostream &operator<<(ostream &os, C container) {
    os << '[';
    bool flag = false;
    for (auto x : container) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    return os << ']';
}
void debug_out() { cerr << endl; }
template<typename Head, typename... Tail>
void debug_out(Head H, Tail... T) {
    cerr << H;
    if (sizeof...(T)) {
        cerr << ", ";
    }
    debug_out(T...);
}
#define debug(...) cerr << #__VA_ARGS__ << " = ", debug_out(__VA_ARGS__)
#else
#define debug(...) 0xF
#endif











vector<pi> adj[200200];
vector<int> cycle;
vector<int> cycle_edges;

bool vis[200200];
int par[200200];
int paredge[200200];



bool is_cycle[200200];

bool is_cycle_edge[200200];





void dfs(int cur, int p = -1) {
    vis[cur] = true;
    for (auto [nxt, edgeidx] : adj[cur]) {
        if (sz(cycle)) {
            return;
        }
        if (nxt == p) {
            continue;
        }
        if (vis[nxt] == false) {
            paredge[nxt] = edgeidx;
            par[nxt] = cur;
            dfs(nxt, cur);
        }
        else {
            // cycle
            for (int i = cur; i != nxt; i = par[i]) {
                is_cycle[i] = true;
                cycle.push_back(i);
                cycle_edges.push_back(paredge[i]);
                is_cycle_edge[paredge[i]] = true;
            }

            is_cycle[nxt] = true;
            cycle.push_back(nxt);
            cycle_edges.push_back(edgeidx);
            is_cycle_edge[edgeidx] = true;

            return;
        }
    }
}



int root[200200];

int tree_par[20][200200];
int lv[200200];



void tree_dfs(int cur) {
    debug(cur);

    for (auto [nxt, edgeidx] : adj[cur]) {
        if (is_cycle[nxt] || tree_par[0][cur] == nxt) {
            continue;
        }
        tree_par[0][nxt] = cur;
        lv[nxt] = lv[cur] + 1;
        root[nxt] = root[cur];
        tree_dfs(nxt);
    }

}


int getlca(int x, int y) {
    assert(root[x] == root[y]);

    if (lv[x] < lv[y]) {
        swap(x, y);
    }

    int d = lv[x] - lv[y];

    for (int i = 0; i < 20; i++) {
        if (d >> i & 1) {
            x = tree_par[i][x];
        }

    }

    if (x == y) {
        return x;
    }

    for (int i = 19; i >= 0; i--) {
        if (tree_par[i][x] != tree_par[i][y]) {
            x = tree_par[i][x], y = tree_par[i][y];
        }
    }



    return tree_par[0][x];
}



int my[200200];
int ans[200200];



void solve(int cur) {

    for (auto [nxt, edgeidx] : adj[cur]) {
        if (is_cycle[nxt] || tree_par[0][cur] == nxt) {
            continue;
        }
        solve(nxt);
        ans[edgeidx] = my[nxt];
        my[cur] += my[nxt];
    }

}



signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n, m; cin >> n >> m;

    for (int i = 1; i <= n; i++) {
        int a, b; cin >> a >> b;
        adj[a].emplace_back(b, i);
        adj[b].emplace_back(a, i);
    }


    for (int i = 1; i <= n && sz(cycle) == 0; i++) {
        if (vis[i] == false) {
            dfs(i);
        }
    }

    debug(cycle);
    debug(cycle_edges);

    for (auto x : cycle) {
        root[x] = x;
        tree_dfs(x);
    }

    for (int i = 1; i < 20; i++) {
        for (int j = 1; j <= n; j++) {
            tree_par[i][j] = tree_par[i - 1][tree_par[i - 1][j]];
        }
    }


    int cycle_add = 0;

    for (int i = 0; i < m; i++) {
        int x, y, w; cin >> x >> y >> w;

        if (root[x] == root[y]) {
            my[x] += w, my[y] += w;
            debug(getlca(x, y));
            my[getlca(x, y)] -= 2 * w;
        }
        else {
            cycle_add += w;
            my[x] += w, my[y] += w;
        }
    }

    for (auto x : cycle) {
        solve(x);
    }



    for (int i = 1; i <= n; i++) {
        if (is_cycle_edge[i]) {
            cout << cycle_add << '\n';
        }
        else {
            cout << ans[i] << '\n';
        }
    }




















    return 0;
}
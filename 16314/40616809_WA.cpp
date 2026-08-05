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





















signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n, root; cin >> n >> root;

    vector<vector<int>> adj(n);

    for (int i = 1; i < n; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<vector<int>> leaf(n);

    function<void(int, int, int)> dfs = [&](int cur, int p, int pp) {
        if (sz(adj[cur]) == 1) {
            leaf[pp].push_back(cur);
        }

        for (auto nxt : adj[cur]) {
            if (nxt != p) {
                dfs(nxt, cur, pp);
            }
        }
    };

    for (auto x : adj[root]) {
        dfs(x, root, x);
    }


    priority_queue<pi> pq;

    for (int i = 0; i < n; i++) {
        if (sz(leaf[i]) > 0) {
            pq.emplace(sz(leaf[i]), i);
        }
    }

    vector<pi> res;

    while (sz(pq) > 1) {
        auto [c, x] = pq.top(); pq.pop();
        auto [d, y] = pq.top(); pq.pop();

        res.emplace_back(leaf[x].back(), leaf[y].back());
        leaf[x].pop_back();
        leaf[y].pop_back();
        --c, --d;

        if (c > 0) {
            pq.emplace(c, x);
        }
        if (d > 0) {
            pq.emplace(d, y);
        }
    }

    if (sz(pq) == 1) {
        auto [c, x] = pq.top();
        while (sz(leaf[x]) > 0) {
            res.emplace_back(root, leaf[x].back());
            leaf[x].pop_back();
        }
    }



    cout << sz(res) << '\n';
    for (auto [x, y] : res) {
        cout << x << ' ' << y << '\n';
    }












    return 0;
}
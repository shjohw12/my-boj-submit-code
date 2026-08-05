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






    int n, m, Q; cin >> n >> m >> Q;
    vector<pi> edges(m);
    for (int i = 0; i < m; i++) {
        cin >> edges[i].first >> edges[i].second;
        --edges[i].first, --edges[i].second;
    }

    vector<pair<char, int>> query(Q);
    vector<int> erased(m);
    for (int i = 0; i < Q; i++) {
        cin >> query[i].first >> query[i].second;
        --query[i].second;
        if (query[i].first == 'U') {
            erased[query[i].second] = 1;
        }
    }


    reverse(all(query));


    vector<int> dist(n, inf);
    dist[0] = 0;

    vector<vector<int>> adj(n);

    for (int i = 0; i < m; i++) {
        if (erased[i] == 0) {
            auto [a, b] = edges[i];
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
    }

    auto bfs = [&](int src)->void {
        vector<int> que(1, src);

        for (int top = 0; top < sz(que); top++) {
            int cur = que[top];

            for (auto nxt : adj[cur]) {
                if (dist[nxt] > dist[cur] + 1) {
                    dist[nxt] = dist[cur] + 1;
                    que.push_back(nxt);
                }
            }
        }
    };

    bfs(0);

    vector<int> res;

    for (auto [t, p] : query) {
        if (t == 'U') {
            auto [a, b] = edges[p];

            if (dist[a] > dist[b]) {
                swap(a, b);
            }

            adj[a].push_back(b);
            adj[b].push_back(a);

            bfs(a);
        }
        else {
            if (dist[p] == inf) {
                res.push_back(-1);
            }
            else {
                res.push_back(dist[p]);
            }
        }
    }

    reverse(all(res));


    for (auto x : res) {
        cout << x << '\n';
    }




















    return 0;
}
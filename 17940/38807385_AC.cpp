// #pragma GCC optimize("Ofast")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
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







    int n, T; cin >> n >> T;
    vector<int> color(n);

    for (int i = 0; i < n; i++) {
        cin >> color[i];
    }

    vector<vector<tuple<int, int, int>>> adj(n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int a; cin >> a;
            if (a > 0) {
                adj[i].emplace_back(j, color[i] != color[j], a);
                adj[j].emplace_back(i, color[i] != color[j], a);
            }
        }
    }

    vector<pi> dist(n, pi(inf, inf));
    dist[0] = pi(0, 0);

    using t3 = tuple<int, int, int>;

    priority_queue<t3, vector<t3>, greater<t3>> pq;

    pq.emplace(0, 0, 0);

    while (sz(pq)) {
        auto [d1, d2, cur] = pq.top(); pq.pop();
        if (dist[cur] != pi(d1, d2)) {
            continue;
        }

        for (auto [nxt, nd1, nd2] : adj[cur]) {
            pi nd = pi(d1 + nd1, d2 + nd2);
            if (dist[nxt] > nd) {
                dist[nxt] = nd;
                pq.emplace(nd.first, nd.second, nxt);
            }
        }
    }





    cout << dist[T].first << ' ' << dist[T].second << '\n';














    return 0;
}
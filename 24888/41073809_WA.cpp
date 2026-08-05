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






    int n, m; cin >> n >> m;
    vector<vector<pi>> adj(n);

    while (m--) {
        int a, b, c; cin >> a >> b >> c;
        --a, --b;
        adj[a].emplace_back(b, c);
        adj[b].emplace_back(a, c);
    }

    vector<int> W(n);
    for (int i = 0; i < n; i++) {
        cin >> W[i];
    }
    W[0] = 0;
    W[n - 1] = 1;

    priority_queue<pi, vector<pi>, greater<pi>> pq;

    vector<int> dist(n, inf);
    pq.emplace(dist[0] = 0, 0);

    while (sz(pq)) {
        auto [d, cur] = pq.top(); pq.pop();

        if (dist[cur] != d) {
            continue;
        }

        for (auto [nxt, w] : adj[cur]) {
            if (dist[nxt] > d + w) {
                pq.emplace(dist[nxt] = d + w, nxt);
            }
        }
    }

    vector<pi> v;

    for (int i = 0; i < n; i++) {
        if (W[i] == 1) {
            v.emplace_back(dist[i], i);
        }
    }

    sort(all(v), greater<pi>());

    debug(dist);
    debug(v);

    for (int i = 1; i < n; i++) {
        if (v[i].first == v[i - 1].first) {
            cout << -1 << '\n';
            return 0;
        }
    }

    if (v[0].second != n - 1) {
        cout << -1 << '\n';
        return 0;
    }


    int S = 0;


    vector<int> dist2(n, inf);
    dist2[0] = 0;

    vector<int> par(n, -1);

    bool ok = true;

    vector<vector<int>> res;
    res.push_back(vector<int>(1, 0));

    int cnt = 1;

    while (sz(v)) {
        auto [_, T] = v.back(); v.pop_back();
        pq.emplace(dist2[S], S);

        while (sz(pq)) {
            auto [d, cur] = pq.top(); pq.pop();

            if (dist2[cur] != d) {
                continue;
            }

            for (auto [nxt, w] : adj[cur]) {
                if (dist2[nxt] > d + w && d + w <= dist[T]) {
                    pq.emplace(dist2[nxt] = d + w, nxt);
                    par[nxt] = cur;
                }
            }
        }

        if (dist2[T] != dist[T]) {
            ok = false;
            break;
        }

        vector<int> vv;

        for (int i = T; i != S; i = par[i]) {
            ++cnt;
            vv.push_back(i);
        }

        reverse(all(vv));
        res.push_back(vv);

        S = T;
    }



    if (ok) {
        cout << cnt << '\n';

        vector<int> vvv;

        for (auto &rr : res) {
            for (auto x : rr) {
                vvv.push_back(x);
            }
        }

        for (int i = 1; i < sz(vvv); i++) {
            int L = vvv[i - 1];
            int R = vvv[i];

            bool flag = false;

            for (auto [nxt, w] : adj[L]) {
                if (nxt == R && w == dist[R] - dist[L]) {
                    flag = true;
                }
            }

            assert(flag);
        }

        for (auto x : vvv) {
            cout << x + 1 << ' ';
        }

        cout << '\n';


    }
    else {
        cout << -1 << '\n';
    }


























    return 0;
}
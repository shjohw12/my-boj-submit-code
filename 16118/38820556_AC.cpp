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







    int n, m; cin >> n >> m;

    vector<vector<pi>> adj(n);

    while (m--) {
        int a, b, c; cin >> a >> b >> c;
        --a, --b;
        c *= 2;
        adj[a].emplace_back(b, c);
        adj[b].emplace_back(a, c);
    }

    vector<int> fdist(n, inf);
    fdist[0] = 0;

    priority_queue<pi, vector<pi>, greater<pi>> fpq;

    fpq.emplace(0, 0);

    while (sz(fpq)) {
        auto [d, cur] = fpq.top(); fpq.pop();

        if (fdist[cur] != d) {
            continue;
        }

        for (auto [nxt, w] : adj[cur]) {
            if (fdist[nxt] > d + w) {
                fdist[nxt] = d + w;
                fpq.emplace(fdist[nxt], nxt);
            }
        }
    }

    vector<vector<int>> wdist(n, vector<int>(2, inf));
    wdist[0][0] = 0;

    using t3 = tuple<int, int, int>;

    priority_queue<t3, vector<t3>, greater<t3>> wpq;

    wpq.emplace(0, 0, 0);

    while (sz(wpq)) {
        auto [d, st, cur] = wpq.top(); wpq.pop();

        if (wdist[cur][st] != d) {
            continue;
        }

        for (auto [nxt, w] : adj[cur]) {
            int nd = d + (st == 0 ? w / 2 : w * 2);

            if (wdist[nxt][st ^ 1] > nd) {
                wdist[nxt][st ^ 1] = nd;
                wpq.emplace(nd, st ^ 1, nxt);
            }
        }
    }

    debug(fdist);
    debug(wdist);

    int res = 0;


    for (int i = 1; i < n; i++) {
        if (fdist[i] < wdist[i][0] && fdist[i] < wdist[i][1]) {
            ++res;
        }
    }


    cout << res << '\n';
























    return 0;
}
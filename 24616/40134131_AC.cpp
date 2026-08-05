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






    int n; cin >> n;
    vector<vector<pi>> v(11);

    for (int i = 0; i < n; i++) {
        int x, y; cin >> x >> y;
        v[y].emplace_back(x, i);
    }

    for (int i = 0; i < 11; i++) {
        sort(all(v[i]));
    }


    vector<tuple<int, int, int>> edges;


    auto getdist = [&](int x, int y) {
        return x * x + y * y;
    };

    for (int i = 0; i < 11; i++) {

        for (auto [x, s] : v[i]) {

            for (int j = 0; j < 11; j++) {
                auto it = lower_bound(all(v[j]), pi(x, 0));
                if (i == j) {
                    ++it;
                }

                if (it != v[j].end()) {
                    auto [xx, t] = *it;
                    edges.emplace_back(getdist(x - xx, i - j), s, t);
                }

                if (i == j) {
                    --it;
                }

                if (it != v[j].begin()) {
                    --it;
                    auto [xx, t] = *it;
                    edges.emplace_back(getdist(x - xx, i - j), s, t);
                }
            }

        }
    }



    vector<int> par(n, -1);


    function<int(int)> Find = [&](int x) {
        if (par[x] == -1) {
            return x;
        }
        par[x] = Find(par[x]);
        return par[x];
    };


    sort(all(edges));


    int res = 0;

    for (auto [w, s, t] : edges) {
        s = Find(s), t = Find(t);
        if (s != t) {
            res += w;
            par[s] = t;
        }
    }


    cout << res << '\n';
























    return 0;
}
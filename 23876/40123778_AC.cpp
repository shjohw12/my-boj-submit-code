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






    int TC; cin >> TC;
    while (TC--) {
        int n, m; cin >> n >> m;
        vector<int> par(n, -1);

        function<int(int)> Find = [&](int x) {
            if (par[x] == -1) {
                return x;
            }
            par[x] = Find(par[x]);
            return par[x];
        };

        auto Union = [&](int x, int y) {
            x = Find(x), y = Find(y);
            if (x != y) {
                par[x] = y;
            }
        };

        while (m--) {
            int a, b; cin >> a >> b;
            --a, --b;
            Union(a, b);
        }

        vector<int> v[2];
        int s = Find(0);
        int t = Find(n - 1);

        if (s == t) {
            cout << 0 << '\n';
            continue;
        }

        vector<vector<int>> F(n);

        for (int i = 0; i < n; i++) {
            int f = Find(i);
            if (f == s) {
                v[0].push_back(i);
            }
            else if (f == t) {
                v[1].push_back(i);
            }
            else {
                F[f].push_back(i);
            }
        }

        int res = inf;

        auto sq = [](int x) {
            return x * x;
        };

        for (auto x : v[0]) {
            auto it = lower_bound(all(v[1]), x);

            if (it != v[1].end()) {
                res = min(res, sq(*it - x));
            }
            if (it != v[1].begin()) {
                --it;
                res = min(res, sq(*it - x));
            }
        }

        debug("HI");

        for (int i = 0; i < n; i++) {
            if (i == s || i == t) {
                continue;
            }
            debug(i);
            int res1 = inf, res2 = inf;

            for (auto x : F[i]) {
                auto it = lower_bound(all(v[0]), x);

                if (it != v[0].end()) {
                    res1 = min(res1, sq(*it - x));
                }
                if (it != v[0].begin()) {
                    --it;
                    res1 = min(res1, sq(*it - x));
                }


                it = lower_bound(all(v[1]), x);

                if (it != v[1].end()) {
                    res2 = min(res2, sq(*it - x));
                }
                if (it != v[1].begin()) {
                    --it;
                    res2 = min(res2, sq(*it - x));
                }
            }

            res = min(res, res1 + res2);
        }




        cout << res << '\n';




















    }






















    return 0;
}
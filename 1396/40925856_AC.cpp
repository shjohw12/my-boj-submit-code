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











struct Query {
    int mid, le, ri, a, b, idx;
    Query(int mid = 0, int le = 0, int ri = 0, int a = 0, int b = 0, int idx = 0) : mid(mid), le(le), ri(ri), a(a), b(b), idx(idx) {}
    bool operator<(Query O) const {
        return mid < O.mid;
    }
};









signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n, m; cin >> n >> m;
    vector<tuple<int, int, int>> edges(m);
    for (int i = 0; i < m; i++) {
        auto &[c, a, b] = edges[i];
        cin >> a >> b >> c;
        --a, --b;
    }

    sort(all(edges));

    int Q; cin >> Q;
    vector<Query> query(Q);
    for (int i = 0; i < Q; i++) {
        auto &[mid, le, ri, a, b, idx] = query[i];
        le = 0, ri = m - 1;
        mid = (le + ri) / 2;
        cin >> a >> b;
        --a, --b;
        idx = i;
    }


    vector<pi> res(Q, pi(-1, -1));

    while (sz(query)) {

        sort(all(query));

        vector<Query> query_nxt;

        vector<int> par(n, -1);
        vector<int> zmrl(n, 1);

        function<int(int)> Find = [&](int x) {
            if (par[x] == -1) {
                return x;
            }
            par[x] = Find(par[x]);
            return par[x];
        };

        auto check = [&](int x, int y)->bool {
            x = Find(x), y = Find(y);
            return x == y;
        };

        auto Union = [&](int x, int y)->bool {
            x = Find(x), y = Find(y);
            if (x != y) {
                par[x] = y;
                zmrl[y] += zmrl[x];
                return true;
            }
            return false;
        };


        int w = 0;

        for (int i = 0, j = 0; i < m;) {
            auto [c, a, b] = edges[i];

            if (Union(a, b)) {
                w = c;
            }

            while (j < sz(query) && query[j].mid == i) {
                auto [mid, le, ri, x, y, idx] = query[j];
                if (check(x, y)) {
                    res[idx] = pi(w, zmrl[Find(x)]);
                    ri = mid - 1;
                    if (le <= ri) {
                        query_nxt.emplace_back((le + ri) / 2, le, ri, x, y, idx);
                    }
                }
                else {
                    le = mid + 1;
                    if (le <= ri) {
                        query_nxt.emplace_back((le + ri) / 2, le, ri, x, y, idx);
                    }
                }

                ++j;
            }

            if (j == sz(query)) {
                break;
            }

            ++i;
        }

        swap(query, query_nxt);
    }



    for (int i = 0; i < Q; i++) {
        if (res[i].first == -1) {
            cout << -1 << '\n';
        }
        else {
            cout << res[i].first << ' ' << res[i].second << '\n';
        }
    }
















    return 0;
}
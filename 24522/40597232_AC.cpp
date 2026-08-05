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
















int f(int x, int y) {
    if (x == 0) {
        return y;
    }
    return x;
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
    vector<pi> a(n), b(m);

    for (int i = 0; i < n; i++) {
        cin >> a[i].first >> a[i].second;
    }
    for (int i = 0; i < m; i++) {
        cin >> b[i].first >> b[i].second;
    }

    vector<int> s, t;

    auto g = [&](vector<pi> &a, vector<int> &s)->void {
        int n = sz(a);
        for (int i = 1; i < n; i++) {
            auto [x, y] = a[i - 1];
            auto [xx, yy] = a[i];

            int d = f(xx - x, yy - y);

            s.push_back(abs(d));

            if (i != n - 1) {
                auto [xxx, yyy] = a[i + 1];
                int e = f(xxx - xx, yyy - yy);

                if (yyy - yy == e) {
                    e *= -1;
                }


                if (d * e > 0) {
                    s.push_back(0);
                }
                else {
                    s.push_back(-1);
                }
            }
        }
    };

    g(a, s);
    g(b, t);

    debug(s);
    debug(t);

    auto kmp = [&](vector<int> &s, vector<int> &tt)->int {
        auto t = tt;

        t.pop_back();
        reverse(all(t));
        t.pop_back();
        reverse(all(t));

        vector<int> fail(sz(t));

        for (int i = 1, j = 0; i < sz(t); i++) {
            while (j && t[i] != t[j]) {
                j = fail[j - 1];
            }
            if (t[i] == t[j]) {
                fail[i] = ++j;
            }
        }


        int ret = 0;

        for (int i = 0, j = 0; i < sz(s); i++) {
            while (j && s[i] != t[j]) {
                j = fail[j - 1];
            }

            if (s[i] == t[j]) {
                if (j == sz(t) - 1 && i + 1 < sz(s) && i - sz(t) >= 0) {
                    if (s[i + 1] >= tt.back() && s[i - sz(t)] >= tt[0]) {
                        ++ret;
                    }
                    j = fail[j];
                }
                else {
                    ++j;
                }
            }
        }

        return ret;
    };



    int res = kmp(s, t);

    vector<int> tt;
    reverse(all(b));
    g(b, tt);

    if (t != tt) {
        res += kmp(s, tt);
    }



    cout << res << '\n';























    return 0;
}
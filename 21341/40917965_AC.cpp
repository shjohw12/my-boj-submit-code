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


















mt19937 rng(0x971111);
inline int randint(int mn, int mx) {
    return uniform_int_distribution<int>(mn, mx)(rng);
}


signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n; cin >> n;
    int ax, ay; cin >> ax >> ay;
    int bx, by; cin >> bx >> by;

    vector<pi> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i].first >> a[i].second;
    }


    auto valid = [&](int x)->bool {
        return 1 <= x && x <= n;
    };

    auto f = [&](pi s, pi t)->bool {
        if (s == t) {
            return true;
        }

        set<pi> se;
        for (int i = 0; i < n; i++) {
            int x = s.first + a[i].first;
            int y = s.second + a[i].second;
            if (valid(x) && valid(y)) {
                if (pi(x, y) == t) {
                    return true;
                }
                se.emplace(x, y);
            }
        }

        for (int i = 0; i < n; i++) {
            int x = t.first - a[i].first;
            int y = t.second - a[i].second;
            if (se.find(pi(x, y)) != se.end()) {
                return true;
            }
        }

        return false;
    };



    if (f(pi(ax, ay), pi(bx, by))) {
        cout << "Alice wins" << '\n';
        return 0;
    }


    for (int tt = 0; tt < 30; tt++) {
        int x = randint(1, n);
        int y = randint(1, n);

        if (f(pi(bx, by), pi(x, y)) == false) {
            cout << "tie" << ' ' << x << ' ' << y << '\n';
            return 0;
        }
    }

    cout << "Bob wins" << '\n';
























    return 0;
}
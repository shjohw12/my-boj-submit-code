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
        array<pi, 3> a;
        for (auto &[x, y] : a) {
            cin >> x >> y;
        }

        int res = inf;

        for (int bit = 0; bit < 8; bit++) {
            for (int i = 0; i < 3; i++) {
                if (bit >> i & 1) {
                    swap(a[i].first, a[i].second);
                }
            }

            int ga = a[0].first + a[1].first + a[2].first;
            int se = max({ a[0].second,a[1].second,a[2].second });

            res = min(res, ga * se);

            for (int i = 0; i < 3; i++) {
                for (int j = i + 1; j < 3; j++) {
                    ga = max(a[i].first + a[j].first, a[3 - i - j].first);
                    se = max(a[i].second, a[j].second) + a[3 - i - j].second;
                    // if (ga * se == 36) {
                    //     debug(a, i, j);
                    // }
                    res = min(res, ga * se);
                }
            }



            for (int i = 0; i < 3; i++) {
                if (bit >> i & 1) {
                    swap(a[i].first, a[i].second);
                }
            }
        }


        cout << res << '\n';

    }






















    return 0;
}
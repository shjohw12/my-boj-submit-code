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







    int n; cin >> n;

    vector<pi> a(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i].first >> a[i].second;
    }

    sort(all(a));

    using P = pair<double, int>;

    P dp1, dp2;

    debug(a);


    for (int i = 0; i < n;) {

        debug(dp1, dp2);

        int j = i;

        while (a[i].first == a[j].first) {
            ++j;
        }

        if (i == 0) {
            dp1 = P(0., a[i].second);
            dp2 = P(0., a[j - 1].second);
        }
        else {
            int px = a[i - 1].first;
            int cx = a[i].first;

            debug(px, cx);

            double d1 = dp1.first + hypot(px - cx, dp1.second - a[i].second);
            double d2 = dp2.first + hypot(px - cx, dp2.second - a[i].second);

            debug(dp1.second - a[i].second);
            debug(dp2.second - a[i].second);

            P t1 = P(max(d1, d2), a[i].second);

            d1 = dp1.first + hypot(px - cx, dp1.second - a[j - 1].second);
            d2 = dp2.first + hypot(px - cx, dp2.second - a[j - 1].second);

            debug(dp1.second - a[j - 1].second);
            debug(dp2.second - a[j - 1].second);


            P t2 = P(max(d1, d2), a[j - 1].second);

            swap(dp1, t1);
            swap(dp2, t2);
        }

        debug(dp1, dp2);


        i = j;
    }



    cout << max(dp1.first, dp2.first) << '\n';

















    return 0;
}
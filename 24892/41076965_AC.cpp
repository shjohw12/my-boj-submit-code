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















const int mod = int(1e9) + 7;

int POW(int a, int b) {
    int ret = 1;
    for (; b; b >>= 1, a = ll(a) * a % mod) {
        if (b & 1) {
            ret = ll(ret) * a % mod;
        }
    }

    return ret;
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
    int a, b; cin >> a >> b;


    int res = 0;

    for (int k = 1; k <= n; k++) {

        int x1 = a;
        x1 += (k - 1) * (b - a) % mod * POW(n, mod - 2) % mod;
        if (x1 >= mod) {
            x1 -= mod;
        }

        int y1 = (x1 - a) * (x1 - b) % mod;
        if (y1 < 0) {
            y1 += mod;
        }

        int x2 = a;
        x2 += k * (b - a) % mod * POW(n, mod - 2) % mod;
        if (x2 >= mod) {
            x2 -= mod;
        }
        int y2 = (x2 - a) * (x2 - b) % mod;
        if (y2 < 0) {
            y2 += mod;
        }
        debug(x1, y1, x2, y2);


        res += x1 * y2 % mod - x2 * y1 % mod;
        res %= mod;
        if (res < 0) {
            res += mod;
        }
    }


    res = res * POW(2, mod - 2) % mod;

    cout << res << '\n';





















    return 0;
}
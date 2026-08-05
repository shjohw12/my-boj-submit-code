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















char s[205];

pi dp[205][205];


const int mod = int(1e5);

int f(char l, char r) {
    if (l == '(') {
        return r == ')' || r == '?';
    }
    if (l == '[') {
        return r == ']' || r == '?';
    }
    if (l == '{') {
        return r == '}' || r == '?';
    }
    if (l == '?') {
        if (r == '?') {
            return 3;
        }
        return r == ')' || r == ']' || r == '}';
    }
    return 0;
}

pi solve(int l, int r) {
    if (l > r) {
        return pi(1, 0);
    }

    pi &ret = dp[l][r];
    if (ret.first != -1) {
        return ret;
    }
    ret = pi(0, 0);

    for (int i = l + 1; i <= r; i += 2) {
        int x = f(s[l], s[i]);
        auto [y, z] = solve(l + 1, i - 1);

        y *= x;
        if (y >= mod) {
            z = 1;
            y %= mod;
        }

        auto [yy, zz] = solve(i + 1, r);

        y *= yy;
        if (y >= mod) {
            z = 1;
            y %= mod;
        }
        if (zz == 1) {
            z = 1;
        }

        ret.first += y;
        if (ret.first >= mod) {
            ret.second = 1;
            ret.first %= mod;
        }

        if (z == 1) {
            ret.second = 1;
        }
    }

    return ret;
}



signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    // ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n; cin >> n >> s;
    if (n % 2 != 0) {
        cout << 0 << '\n';
        return 0;
    }

    memset(dp, -1, sizeof(dp));

    auto [res, z] = solve(0, n - 1);

    if (z) {
        printf("%05lld\n", res);
    }
    else {
        cout << res << '\n';
    }






















    return 0;
}
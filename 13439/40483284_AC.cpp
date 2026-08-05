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















array<int, 168> dp[1010][105];


const int mod = int(1e9) + 9;

array<int, 168> operator+(array<int, 168> L, array<int, 168> R) {
    array<int, 168> ret;
    for (int i = 0; i < 168; i++) {
        ret[i] = (L[i] + R[i]) % mod;
    }
    return ret;
}


array<int, 168> solve(int n, int m) {
    if (dp[n][m][0] != -1) {
        return dp[n][m];
    }
    return dp[n][m] = solve(n, m - 1) + solve(n - 1, m);
};



signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);





    vector<int> pr(1, 2);
    for (int i = 3; i < 1000; i += 2) {
        bool ok = true;
        for (int j = 2; j * j <= i; j++) {
            if (i % j == 0) {
                ok = false;
                break;
            }
        }
        if (ok) {
            pr.push_back(i);
        }
    }


    for (int i = 0; i < 1010; i++) {
        for (int j = 0; j < 105; j++) {
            dp[i][j][0] = -1;
        }
    }

    for (int i = 1; i < 1010; i++) {
        dp[i][0][0] = 0;
        int x = i;
        for (int j = 0; j < sz(pr); j++) {
            while (x % pr[j] == 0) {
                x /= pr[j];
                dp[i][0][j]++;
            }
        }
    }

    for (int i = 1; i < 105; i++) {
        dp[0][i][0] = 0;
    }

    int n, m; cin >> n >> m;

    array<int, 168> ret = solve(n, m);

    debug(ret);

    int res = 1;

    for (int i = 0; i < 168; i++) {
        res = res * (ret[i] + 1) % mod;
    }


    cout << res << '\n';





















    return 0;
}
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















char A[3030][3030];
int dp[3030][3030][3];
int psum[3030][3030][3];
// int cursum[3030][3];

const int mod = int(1e9) + 7;


void add(int &x, int y) {
    x += y;
    if (x >= mod) {
        x -= y;
    }
    if (x < 0) {
        x += mod;
    }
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
    for (int i = 1; i <= n; i++) {
        cin >> (A[i] + 1);
    }

    int res = 0;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            for (int k = 0; k < 3; k++) {
                add(psum[i][j][k], psum[i - 1][j][k]);
                add(psum[i][j][k], psum[i][j - 1][k]);
                add(psum[i][j][k], -psum[i - 1][j - 1][k]);
            }

            if (A[i][j] == 'E') {
                add(dp[i][j][0], 1);
            }
            else if (A[i][j] == 'S') {
                add(dp[i][j][1], psum[i][j][0]);
            }
            else if (A[i][j] == 'M') {
                add(dp[i][j][2], psum[i][j][1]);
            }
            else {
                throw;
            }

            for (int k = 0; k < 3; k++) {
                add(psum[i][j][k], dp[i][j][k]);
            }

            add(res, dp[i][j][2]);

            // debug(i, j, dp[i][j][0], dp[i][j][1], dp[i][j][2]);
        }
        // memset(cursum, 0, sizeof(cursum));
    }

    // cout << res << '\n';
    cout << psum[n][m][2] << '\n';




















    return 0;
}
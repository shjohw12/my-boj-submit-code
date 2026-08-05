#include<bits/stdc++.h>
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



    int n, m; cin >> n >> m;
    vector<tuple<int, int, int>> A(m);
    for (auto &[r, b, d] : A) {
        cin >> r >> b >> d;
    }

    vector<vector<int>> dp(55, vector<int>(55, -1));
    dp[0][0] = 0;

    for (auto [r, b, d] : A) {
        auto dp_nxt = dp;

        for (int i = 0; i <= 50; i++) {
            for (int j = 0; j <= 50; j++) {
                if (dp[i][j] == -1) {
                    continue;
                }

                int rr = i + r;
                int bb = j + b;
                if (rr <= 50 && bb <= 50) {
                    dp_nxt[rr][bb] = max(dp_nxt[rr][bb], dp[i][j] + d);
                }
            }
        }

        swap(dp, dp_nxt);
    }

    vector<pi> res;

    for (int i = 1; i <= n; i++) {
        int r, b; cin >> r >> b;
        res.emplace_back(dp[r][b] == -1 ? 0 : dp[r][b], i);
    }

    sort(all(res));

    for (auto [i, j] : res) {
        cout << j << ' ' << i << '\n';
    }























    return 0;
}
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















int A[100100];
int dp[21][21][2];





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
        int n; cin >> n;
        for (int i = 0; i < n; i++) {
            cin >> A[i];
        }
        if (n > 21) {
            for (int i = 0; i < n; i++) {
                cout << "NO" << '\n';
            }
            continue;
        }

        priority_queue<tuple<int, int, int, int>> pq;
        for (int i = 0; i < n; i++) {
            memset(dp, 0x3f, sizeof(dp));
            dp[i][i][0] = 0;
            pq.emplace(0, i, i, 0);

            while (sz(pq)) {
                auto [d, l, r, b] = pq.top(); pq.pop();
                if (dp[l][r][b] != d) {
                    continue;
                }
                if (l != 0) {
                    int dd = b == 0 ? A[l] - A[l - 1] : A[r] - A[l - 1];
                    if (dd >= 2 * d && dd < dp[l - 1][r][0]) {
                        dp[l - 1][r][0] = dd;
                        pq.emplace(dd, l - 1, r, 0);
                    }
                }
                if (r != n - 1) {
                    int dd = b == 0 ? A[r + 1] - A[l] : A[r + 1] - A[r];
                    if (dd >= 2 * d && dd < dp[l][r + 1][1]) {
                        dp[l][r + 1][1] = dd;
                        pq.emplace(dd, l, r + 1, 1);
                    }
                }
            }

            cout << (dp[0][n - 1][0] != inf || dp[0][n - 1][1] != inf ? "YES" : "NO") << '\n';
        }



    }






















    return 0;
}
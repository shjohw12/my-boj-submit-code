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

















pi A[55];
pi B[55];
pi C[55];
int D[55];
int dp[2][55][55][55][3];


void mkmax(int &x, int y) {
    if (y > x) {
        x = y;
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






    int n; cin >> n;

    for (int i = 1; i <= n; i++) {
        cin >> A[i].second >> A[i].first;
    }

    for (int i = 1; i <= n; i++) {
        cin >> B[i].second >> B[i].first;
    }

    for (int i = 1; i <= n; i++) {
        cin >> C[i].second >> C[i].first;
    }

    sort(A + 1, A + n + 1);
    sort(B + 1, B + n + 1);
    sort(C + 1, C + n + 1);

    for (int i = 1; i <= n; i++) {
        cin >> D[i];
    }

    for (int t = 1; t <= n; t++) {
        int nxt = t & 1;
        int cur = nxt ^ 1;
        memset(dp[nxt], -1, sizeof(dp[nxt]));
        for (int a = 0; a <= n; a++) {
            for (int b = 0; b <= n; b++) {
                for (int c = 0; c <= n; c++) {

                    for (int d = 0; d < 3; d++) {
                        if (a < n) {
                            mkmax(dp[cur][a + 1][b][c][d], dp[cur][a][b][c][d]);
                        }
                        if (b < n) {
                            mkmax(dp[cur][a][b + 1][c][d], dp[cur][a][b][c][d]);
                        }
                        if (c < n) {
                            mkmax(dp[cur][a][b][c + 1][d], dp[cur][a][b][c][d]);
                        }
                    }

                    if (dp[cur][a][b][c][0] != -1) {
                        // B 사용
                        if (b < n && B[b + 1].first <= D[t]) {
                            mkmax(dp[nxt][a][b + 1][c][1], dp[cur][a][b][c][0] + B[b + 1].second);
                        }

                        // C 사용
                        if (c < n && C[c + 1].first <= D[t]) {
                            mkmax(dp[nxt][a][b][c + 1][2], dp[cur][a][b][c][0] + C[c + 1].second);
                        }
                    }


                    if (dp[cur][a][b][c][1] != -1) {
                        // A 사용
                        if (a < n && A[a + 1].first <= D[t]) {
                            mkmax(dp[nxt][a + 1][b][c][0], dp[cur][a][b][c][1] + A[a + 1].second);
                        }

                        // C 사용
                        if (c < n && C[c + 1].first <= D[t]) {
                            mkmax(dp[nxt][a][b][c + 1][2], dp[cur][a][b][c][1] + C[c + 1].second);
                        }
                    }

                    if (dp[cur][a][b][c][2] != -1) {
                        // A 사용
                        if (a < n && A[a + 1].first <= D[t]) {
                            mkmax(dp[nxt][a + 1][b][c][0], dp[cur][a][b][c][2] + A[a + 1].second);
                        }

                        // B 사용
                        if (b < n && B[b + 1].first <= D[t]) {
                            mkmax(dp[nxt][a][b + 1][c][1], dp[cur][a][b][c][2] + B[b + 1].second);
                        }
                    }

                }
            }
        }
    }

    for (int a = 0; a <= n; a++) {
        for (int b = 0; b <= n; b++) {
            for (int c = 0; c <= n; c++) {
                for (int d = 0; d < 3; d++) {
                    if (a < n) {
                        mkmax(dp[n & 1][a + 1][b][c][d], dp[n & 1][a][b][c][d]);
                    }
                    if (b < n) {
                        mkmax(dp[n & 1][a][b + 1][c][d], dp[n & 1][a][b][c][d]);
                    }
                    if (c < n) {
                        mkmax(dp[n & 1][a][b][c + 1][d], dp[n & 1][a][b][c][d]);
                    }
                }
            }
        }
    }



    int res = -1;
    res = max(res, dp[n & 1][n][n][n][0]);
    res = max(res, dp[n & 1][n][n][n][1]);
    res = max(res, dp[n & 1][n][n][n][2]);


    cout << res << '\n';















    return 0;
}
#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
ostream &operator<<(ostream &os, pair<auto, auto> p) {
    return os << '(' << p.first << ' ' << p.second << ')';
}
template<typename T, size_t N> struct tuplePrinter {
    static ostream &print(ostream &os, T t) { return tuplePrinter<T, N - 1>::print(os, t) << ' ' << get<N - 1>(t); }
};
template<typename T> struct tuplePrinter<T, 1> {
    static ostream &print(ostream &os, T t) { return os << get<0>(t); }
};
template<typename... args> ostream &print_tuple(ostream &os, tuple<args...> t) {
    return tuplePrinter<decltype(t), sizeof...(args)>::print(os << '(', t) << ')';
}
template<typename ...args> ostream &operator<<(ostream &os, const tuple<args...> t) {
    return print_tuple(os, t);
}
ostream &operator<<(ostream &os, priority_queue<auto, auto, auto> v) {
    bool flag = false;
    os << '[';
    while (sz(v)) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << v.top();
        v.pop();
    }
    os << ']';
    return os;
}
template<typename C, typename T = typename enable_if<!is_same<C, string>::value, typename C::value_type>::type>
ostream &operator<<(ostream &os, C container) {
    bool flag = false;
    os << '[';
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


















int dp[105][5050];


signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);








    int n, m, T; cin >> n >> m >> T;

    vector<array<int, 4>> monster(n);

    for (auto &[a, x, y, c] : monster) {
        cin >> a >> x >> y >> c;
    }

    vector<vector<int>> adj(n);
    while (m--) {
        int a, b; cin >> a >> b;
        --a, --b;
        adj[a].push_back(b);
    }

    memset(dp, 0xc0, sizeof(dp));
    dp[1][0] = 0;

    int mx = 0;

    for (int t = 1; t < T; t++) {
        for (int i = 0; i < n; i++) {
            if (dp[t][i] >= 0) {

                for (auto nxt : adj[i]) {
                    dp[t + 1][nxt] = max(dp[t + 1][nxt], dp[t][i] + monster[nxt][3]);
                    mx = max(mx, dp[t + 1][nxt]);
                }
            }
        }
    }


    int res = -1;

    for (int le = 1, ri = 2e9; le <= ri;) {
        int mid = (le + ri) / 2;


        auto [A, X, Y, C] = monster[0];

        if (mid < (A + Y - 1) / Y) {
            le = mid + 1;
            continue;
        }

        memset(dp, 0xc0, sizeof(dp));

        dp[1][0] = 0;

        int curmx = 0;

        for (int t = 1; t < T; t++) {

            for (int i = 0; i < n; i++) {
                if (dp[t][i] >= 0) {

                    for (auto nxt : adj[i]) {

                        auto [a, x, y, c] = monster[nxt];

                        if (mid >= (a + x * t + y - 1) / y) {
                            dp[t + 1][nxt] = max(dp[t + 1][nxt], dp[t][i] + c);
                            curmx = max(curmx, dp[t + 1][nxt]);
                        }

                    }

                }
            }


        }

        if (curmx == mx) {
            res = mid;
            ri = mid - 1;
        }
        else {
            le = mid + 1;
        }

    }














    cout << res << '\n';





    return 0;
}
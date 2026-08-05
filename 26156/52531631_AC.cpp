#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
#ifdef LOCAL
template<typename T1, typename T2>
ostream& operator<<(ostream& os, pair<T1, T2> p) {
    return os << '(' << p.first << ' ' << p.second << ')';
}
template<typename T, size_t N> struct tuplePrinter {
    static ostream& print(ostream& os, T t) { return tuplePrinter<T, N - 1>::print(os, t) << ' ' << get<N - 1>(t); }
};
template<typename T> struct tuplePrinter<T, 1> {
    static ostream& print(ostream& os, T t) { return os << get<0>(t); }
};
template<typename ...args> ostream& print_tuple(ostream& os, tuple<args...> t) {
    return tuplePrinter<decltype(t), sizeof...(args)>::print(os << '(', t) << ')';
}
template<typename ...args> ostream& operator<<(ostream& os, const tuple<args...> t) {
    return print_tuple(os, t);
}
template<typename T1, typename T2, typename T3>
ostream& operator<<(ostream& os, priority_queue<T1, T2, T3> v) {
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
ostream& operator<<(ostream& os, C container) {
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
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;















const int mod = int(1e9) + 7;


int pw[1001001];



signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);


    pw[0] = 1;

    for (int i = 1; i < 1001001; i++) {
        pw[i] = pw[i - 1] * 2 % mod;
    }







    int n;
    string s;
    cin >> n >> s;

    vector<vector<int>> dp(n, vector<int>(4));

    dp[0][0] = s[0] == 'R' ? 1 : 0;


    int res = 0;

    for (int i = 1; i < n; i++) {
        dp[i] = dp[i - 1];

        char ch = s[i];
        if (ch == 'R') {
            dp[i][0] += pw[i];
            dp[i][0] %= mod;
        }
        else if (ch == 'O') {
            dp[i][1] += dp[i - 1][0];
            dp[i][1] %= mod;
        }
        else if (ch == 'C') {
            dp[i][2] += dp[i - 1][1];
            dp[i][2] %= mod;
        }
        else if (ch == 'K') {
            dp[i][3] += dp[i - 1][2];
            dp[i][3] %= mod;
        }

    }



    cout << dp.back()[3] << '\n';
















    return 0;
}
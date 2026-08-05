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















int dp[40][101][101][101];

int solve(int k, int a, int b, int c) {
    if (a == 0 && b == 0 && c == 0) {
        return 0;
    }

    int& ret = dp[k][a][b][c];
    if (ret != inf) {
        return ret;
    }

    if (k & 1) {
        ret = minf;
    }

    if (a != 0) {
        if (k & 1) {
            ret = max(ret, solve(k + 1, a - min(a, k), b, c) + min(a, k));
        }
        else {
            ret = min(ret, solve(k + 1, a - min(a, k), b, c) - min(a, k));
        }
    }
    if (b != 0) {
        if (k & 1) {
            ret = max(ret, solve(k + 1, a, b - min(b, k), c) + min(b, k));
        }
        else {
            ret = min(ret, solve(k + 1, a, b - min(b, k), c) - min(b, k));
        }
    }
    if (c != 0) {
        if (k & 1) {
            ret = max(ret, solve(k + 1, a, b, c - min(c, k)) + min(c, k));
        }
        else {
            ret = min(ret, solve(k + 1, a, b, c - min(c, k)) - min(c, k));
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




    memset(dp, 0x3f, sizeof(dp));

    int a, b, c; cin >> a >> b >> c;


    int ret = solve(1, a, b, c);

    if (ret == 0) {
        cout << "D" << '\n';
    }
    else {
        cout << (ret > 0 ? "F" : "S") << '\n';
    }
















    return 0;
}
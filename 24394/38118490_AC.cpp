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
















// a
// -
// b
int f(int a, int b) {
    if (a % b == 0) {
        return a / b;
    }

    if (a >= 0) {
        return a / b + 1;
    }

    return a / b;
}

// a
// -
// b
int g(int a, int b) {
    if (a % b == 0) {
        return a / b - 1;
    }
    if (a >= 0) {
        return a / b;
    }
    return a / b - 1;
}




signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);



    const int e9 = int(1e9);

    int T; cin >> T;
    while (T--) {
        int n, S; cin >> n >> S;
        int a = -1, b = -1, c = -1;
        for (int i = 0; i <= n; i++) {
            // b = 0

            int L = f(2 * n * (S - i), e9) - 2 * i;
            int R = g(2 * n * (S + 1 - i), e9) - 2 * i;
            L = max(0LL, L);
            R = min(R, n - i);

            if (i == 1000) {
                debug(L, R);
            }

            if (L <= R) {
                a = i, b = 0, c = L;
                break;
            }

            // b + c = n - i
            L = f(2 * n * (S - i), e9) - i - n;
            R = g(2 * n * (S + 1 - i), e9) - i - n;
            L = max(0LL, L);
            R = min(R, n - i);

            if (i == 1000) {
                debug(L, R);
            }

            if (L <= R) {
                a = i, b = L, c = n - i - L;
                break;
            }
        }

        if (a == -1) {
            cout << -1 << '\n';
        }
        else {
            cout << 2 * a + 2 * b + c << ' ' << a << '\n';
        }
    }






















    return 0;
}
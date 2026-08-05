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














int arr[1001001];

array<int, 2> hsh[1001001];
array<int, 2> rhsh[1001001];

array<int, 2> power = { 100003, 100019 };

array<int, 2> pinv[1001001];

const int mod = 998244353;

array<int, 2> operator-(array<int, 2> L, array<int, 2> R) {
    array<int, 2> ret = L;

    for (auto j : { 0,1 }) {
        ret[j] -= R[j];
        if (ret[j] < 0) {
            ret[j] += mod;
        }
    }
    return ret;
}


int POW(int a, int b) {
    int ret = 1;
    for (; b; b >>= 1, a = ll(a) * a % mod) {
        if (b & 1) {
            ret = ll(ret) * a % mod;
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




    int n; cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
    }

    int Q; cin >> Q;

    array<int, 2> p = { 1,1 };

    for (int i = 1; i <= n; i++) {
        hsh[i] = hsh[i - 1];
        for (auto j : { 0,1 }) {
            hsh[i][j] += ll(p[j]) * arr[i] % mod;
            if (hsh[i][j] >= mod) {
                hsh[i][j] -= mod;
            }
            p[j] = ll(p[j]) * power[j] % mod;
        }
    }

    p = { 1,1 };

    reverse(arr + 1, arr + n + 1);

    for (int i = 1; i <= n; i++) {
        rhsh[i] = rhsh[i - 1];
        for (auto j : { 0,1 }) {
            rhsh[i][j] += ll(p[j]) * arr[i] % mod;
            if (rhsh[i][j] >= mod) {
                rhsh[i][j] -= mod;
            }
            p[j] = ll(p[j]) * power[j] % mod;
        }
    }


    pinv[0] = { 1,1 };
    for (auto j : { 0,1 }) {
        pinv[1][j] = POW(power[j], mod - 2);
    }

    for (int i = 2; i <= n; i++) {
        for (auto j : { 0,1 }) {
            pinv[i][j] = pinv[i - 1][j] * pinv[1][j] % mod;
        }
    }


    while (Q--) {
        int l, r; cin >> l >> r;
        array<int, 2> h = hsh[r];
        h = h - hsh[l - 1];
        // l = 2이면 p가 곱해져있음

        // p 의 l-1 승 으로 나눠야함
        for (auto j : { 0,1 }) {
            h[j] = h[j] * pinv[l - 1][j] % mod;
        }

        tie(l, r) = pair(n + 1 - r, n + 1 - l);
        array<int, 2> hh = rhsh[r];
        hh = hh - rhsh[l - 1];

        for (auto j : { 0,1 }) {
            hh[j] = hh[j] * pinv[l - 1][j] % mod;
        }

        cout << (h == hh) << "\n";
    }























    return 0;
}
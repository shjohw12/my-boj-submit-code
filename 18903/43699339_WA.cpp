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







typedef complex<long double> base;

void fft(vector<base> &a, bool invert)
{
    int n = sz(a);
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j >= bit; bit >>= 1) j -= bit;
        j += bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        double ang = 2 * M_PI / len * (invert ? -1 : 1);
        base wlen(cos(ang), sin(ang));
        for (int i = 0; i < n; i += len) {
            base w(1);
            for (int j = 0; j < len / 2; j++) {
                base u = a[i + j], v = a[i + j + len / 2] * w;
                a[i + j] = u + v;
                a[i + j + len / 2] = u - v;
                w *= wlen;
            }
        }
    }
    if (invert) {
        for (int i = 0; i < n; i++) a[i] /= n;
    }
}

template <typename T>
vector<T> multiply(const vector<T> &a, const vector<T> &b)
{
    vector<base> fa(all(a)), fb(all(b));
    int n = 1, m = sz(a) + sz(b) - 1;
    while (n < m) n <<= 1;
    fa.resize(n); fb.resize(n);
    fft(fa, false); fft(fb, false);
    for (int i = 0; i < n; i++) fa[i] *= fb[i];
    fft(fa, true);
    vector<T> ret(m);
    for (int i = 0; i < m; i++) ret[i] = static_cast<T>(fa[i].real() + (fa[i].real() > 0 ? 0.5 : -0.5));
    return ret;
}





const int MAXN = 1001001;
const int mod = int(1e6) + 3;

signed fact[MAXN], inv[MAXN], fact_inv[MAXN];

void init() {
    fact[0] = fact[1] = inv[1] = fact_inv[0] = fact_inv[1] = 1;
    for (int i = 2; i < MAXN; i++) {
        fact[i] = ll(fact[i - 1]) * i % mod;
        inv[i] = ll(inv[mod % i]) * (mod - mod / i) % mod;
        fact_inv[i] = ll(fact_inv[i - 1]) * inv[i] % mod;
    }
}

int nCr(int n, int r) {
    return n >= r && r >= 0 ? ll(fact[n]) * fact_inv[n - r] % mod * fact_inv[r] % mod : 0;
}

int nPr(int n, int r) {
    return n >= r && r >= 0 ? ll(fact[n]) * fact_inv[n - r] % mod : 0;
}






signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);



    init();


    int n, k, r; cin >> n >> k >> r;

    vector<int> cnt(r);
    for (int i = 0; i < n; i++) {
        int a; cin >> a;
        ++cnt[a % r];
    }

    vector<vector<int>> dp(r, vector<int>(k + 1, 0));
    for (int i = 0; i <= k; i++) {
        dp[0][i] = nCr(cnt[0], i);
    }

    // 현재 mod가 R인 물건을 사용한다
    for (int R = 1; R < r; R++) {
        // 이항계수 벡터
        vector<int> bino(k + 1);
        for (int i = 0; i <= k; i++) {
            bino[i] = nCr(cnt[R], i);
        }

        vector<vector<int>> dp_nxt(r, vector<int>(k + 1, 0));

        for (int i = 0; i < r; i++) {
            vector<int> v(k + 1);

            int x = i;
            for (int j = 0; j <= k; j++) {
                v[k - j] = dp[x][k - j];
                x += -R + r;
                x %= r;
            }


            vector<int> ret = multiply(bino, v);

            x = i;
            for (int j = 0; j <= k; j++) {
                dp_nxt[x][k - j] += ret[k - j] % mod;
                dp_nxt[x][k - j] %= mod;
                x += -R + r;
                x %= r;
            }
        }


        swap(dp, dp_nxt);

        debug(dp);
    }







    cout << dp[0][k] << '\n';












    return 0;
}
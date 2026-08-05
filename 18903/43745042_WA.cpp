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







const int A1 = 119, B1 = 23, MOD1 = A1 << B1 | 1, R1 = 3;
const int A2 = 17, B2 = 27, MOD2 = A2 << B2 | 1, R2 = 3;



int power1(int a, int n)
{
    int res = 1;
    for (; n; n >>= 1, a = a * a % MOD1)
        if (n & 1) res = res * a % MOD1;
    return res;
}

inline int inv1(int a) { return power1(a, MOD1 - 2); }

void NTT1(vector<int> &a, bool invert)
{
    int N = a.size();
    for (int i = 1, j = 0; i < N; ++i)
    {
        int bit = N >> 1;
        for (; j >= bit; bit >>= 1) j -= bit;
        j += bit;
        if (i < j) swap(a[i], a[j]);
    }
    int ang = invert ? inv1(R1) : R1;
    for (int len = 2; len <= N; len <<= 1)
    {
        int wlen = power1(ang, (A1 << B1) / len);
        for (int i = 0; i < N; i += len)
        {
            int w = 1;

            for (int j = 0; j < len >> 1; ++j)
            {
                int u = a[i | j], v = a[i | j | len >> 1] * w % MOD1;
                a[i | j] = (u + v) % MOD1;
                a[i | j | len >> 1] = (u - v + MOD1) % MOD1;
                w = w * wlen % MOD1;
            }
        }
    }
    if (invert)
    {
        int j = inv1(N);
        for (int &x : a) x = x * j % MOD1;
    }
}


vector<int> multiply1(vector<int> &a, vector<int> &b)
{
    vector<int> fa(all(a));
    vector<int> fb(all(b));
    for_each(all(fa), [](int &a) {a %= MOD1; });
    for_each(all(fb), [](int &b) {b %= MOD1; });
    int N = 1, na = a.size(), nb = b.size();
    while (N < na + nb - 1) N <<= 1;
    fa.resize(N), fb.resize(N);
    NTT1(fa, false), NTT1(fb, false);
    vector<int> ret(N);
    for (int i = 0; i < N; ++i) ret[i] = fa[i] * fb[i] % MOD1;
    NTT1(ret, true);
    return ret;
}




int power2(int a, int n)
{
    int res = 1;
    for (; n; n >>= 1, a = a * a % MOD2)
        if (n & 1) res = res * a % MOD2;
    return res;
}
inline int inv2(int a) { return power2(a, MOD2 - 2); }
void NTT2(vector<int> &a, bool invert)
{
    int N = a.size();
    for (int i = 1, j = 0; i < N; ++i)
    {
        int bit = N >> 1;
        for (; j >= bit; bit >>= 1) j -= bit;
        j += bit;
        if (i < j) swap(a[i], a[j]);
    }
    int ang = invert ? inv2(R2) : R2;
    for (int len = 2; len <= N; len <<= 1)
    {
        int wlen = power2(ang, (A2 << B2) / len);
        for (int i = 0; i < N; i += len)
        {
            int w = 1;

            for (int j = 0; j < len >> 1; ++j)
            {
                int u = a[i | j], v = a[i | j | len >> 1] * w % MOD2;
                a[i | j] = (u + v) % MOD2;
                a[i | j | len >> 1] = (u - v + MOD2) % MOD2;
                w = w * wlen % MOD2;
            }
        }
    }
    if (invert)
    {
        int j = inv2(N);
        for (int &x : a) x = x * j % MOD2;
    }
}

vector<int> multiply2(vector<int> &a, vector<int> &b)
{
    vector<int> fa(all(a));
    vector<int> fb(all(b));
    for_each(all(fa), [](int &a) {a %= MOD2; });
    for_each(all(fb), [](int &b) {b %= MOD2; });
    int N = 1, na = a.size(), nb = b.size();
    while (N < na + nb - 1) N <<= 1;
    fa.resize(N), fb.resize(N);
    NTT2(fa, false), NTT2(fb, false);
    vector<int> ret(N);
    for (int i = 0; i < N; ++i) ret[i] = fa[i] * fb[i] % MOD2;
    NTT2(ret, true);
    return ret;
}




const int MAXN = 1001001;

signed fact[MAXN], inv[MAXN], fact_inv[MAXN];

void init1() {
    fact[0] = fact[1] = inv[1] = fact_inv[0] = fact_inv[1] = 1;
    for (int i = 2; i < MAXN; i++) {
        fact[i] = ll(fact[i - 1]) * i % MOD1;
        inv[i] = ll(inv[MOD1 % i]) * (MOD1 - MOD1 / i) % MOD1;
        fact_inv[i] = ll(fact_inv[i - 1]) * inv[i] % MOD1;
    }
}

void init2() {
    fact[0] = fact[1] = inv[1] = fact_inv[0] = fact_inv[1] = 1;
    for (int i = 2; i < MAXN; i++) {
        fact[i] = ll(fact[i - 1]) * i % MOD2;
        inv[i] = ll(inv[MOD2 % i]) * (MOD2 - MOD2 / i) % MOD2;
        fact_inv[i] = ll(fact_inv[i - 1]) * inv[i] % MOD2;
    }
}

int nCr1(int n, int r) {
    return n >= r && r >= 0 ? ll(fact[n]) * fact_inv[n - r] % MOD1 * fact_inv[r] % MOD1 : 0;
}

int nCr2(int n, int r) {
    return n >= r && r >= 0 ? ll(fact[n]) * fact_inv[n - r] % MOD2 * fact_inv[r] % MOD2 : 0;
}



int xgcd(int a, int b, int &x, int &y) {
    if (b == 0) {
        x = 1, y = 0;
        return a;
    }
    int q = a / b;
    int ret = xgcd(b, a - b * q, x, y);
    tie(x, y) = pair(y, x - y * q);
    return ret;
}

// ax = b (mod n) (0 <= b < n)
// cx = d (mod m) (0 <= d < m)
int solve(int a, int b, int n, int c, int d, int m) {
    int g = gcd(a, b);
    a /= g, b /= g, n /= gcd(n, g);
    int inv, _;
    if (xgcd(a, n, inv, _) != 1) {
        return -1;
    }
    b *= inv;
    g = gcd(c, d);
    c /= g, d /= g, m /= gcd(m, g);
    if (xgcd(c, m, inv, _) != 1) {
        return -1;
    }
    d *= inv;
    g = xgcd(n, m, inv, _);
    if ((d - b) % g) {
        return -1;
    }
    n /= g;
    m *= n;
    // now, m is new modular
    int ret = (__int128(n) * inv % m * (d - b) + b) % m;
    if (ret < 0) {
        ret += m;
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



    int n, k, r; cin >> n >> k >> r;

    vector<int> cnt(r);
    for (int i = 0; i < n; i++) {
        int a; cin >> a;
        ++cnt[a % r];
    }

    vector<vector<int>> dp1(r, vector<int>(k + 1, 0));
    dp1[0][0] = 1;

    init1();

    for (int R = 0; R < r; R++) {
        vector<int> bino(k + 1);
        for (int i = 0; i <= k; i++) {
            bino[i] = nCr1(cnt[R], i);
        }

        vector<vector<int>> dp_nxt(r, vector<int>(k + 1, 0));

        for (int i = 0; i < r; i++) {
            vector<int> v(k + 1);

            int x = i;
            for (int j = 0; j <= k; j++) {
                v[j] = dp1[x][j];
                x += R;
                x %= r;
            }

            vector<int> ret = multiply1(bino, v);

            x = i;
            for (int j = 0; j <= k; j++) {
                dp_nxt[x][j] += ret[j];
                dp_nxt[x][j] %= MOD1;
                x += R;
                x %= r;
            }
        }

        swap(dp1, dp_nxt);
    }

    vector<vector<int>> dp2(r, vector<int>(k + 1, 0));
    dp2[0][0] = 1;

    init2();

    for (int R = 0; R < r; R++) {
        vector<int> bino(k + 1);
        for (int i = 0; i <= k; i++) {
            bino[i] = nCr2(cnt[R], i);
        }

        vector<vector<int>> dp_nxt(r, vector<int>(k + 1, 0));

        for (int i = 0; i < r; i++) {
            vector<int> v(k + 1);

            int x = i;
            for (int j = 0; j <= k; j++) {
                v[j] = dp2[x][j];
                x += R;
                x %= r;
            }

            vector<int> ret = multiply2(bino, v);

            x = i;
            for (int j = 0; j <= k; j++) {
                dp_nxt[x][j] += ret[j];
                dp_nxt[x][j] %= MOD2;
                x += R;
                x %= r;
            }
        }

        swap(dp2, dp_nxt);
    }


    cout << solve(1, dp1[0][k], MOD1, 1, dp2[0][k], MOD2) % (1000003) << '\n';















    return 0;
}
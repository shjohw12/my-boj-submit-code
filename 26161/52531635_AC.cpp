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
 
 
 
using cpx = complex<double>;
const double PI = 3.141592653589793;
const uint8_t lut[] = { 0,128,64,192,32,160,96,224,16,144,80,208,48,176,112,240,8,136,72,200,40,168,104,232,24,152,88,216,56,184,120,248,4,132,68,196,36,164,100,228,20,148,84,212,52,180,116,244,12,140,76,204,44,172,108,236,28,156,92,220,60,188,124,252,2,130,66,194,34,162,98,226,18,146,82,210,50,178,114,242,10,138,74,202,42,170,106,234,26,154,90,218,58,186,122,250,6,134,70,198,38,166,102,230,22,150,86,214,54,182,118,246,14,142,78,206,46,174,110,238,30,158,94,222,62,190,126,254,1,129,65,193,33,161,97,225,17,145,81,209,49,177,113,241,9,137,73,201,41,169,105,233,25,153,89,217,57,185,121,249,5,133,69,197,37,165,101,229,21,149,85,213,53,181,117,245,13,141,77,205,45,173,109,237,29,157,93,221,61,189,125,253,3,131,67,195,35,163,99,227,19,147,83,211,51,179,115,243,11,139,75,203,43,171,107,235,27,155,91,219,59,187,123,251,7,135,71,199,39,167,103,231,23,151,87,215,55,183,119,247,15,143,79,207,47,175,111,239,31,159,95,223,63,191,127,255 };
 
 
 
void fft(vector<cpx>& v, bool inv) {
    int n = sz(v);
    for (int i = 0, sh = 24 - __lg(n); i < n; i++) {
        int j = ((lut[i & 0xff] << 16) | (lut[i >> 8 & 0xff] << 8) | (lut[i >> 16 & 0xff])) >> sh;
        if (i < j) {
            swap(v[i], v[j]);
        }
    }
    for (int len = 2; len <= n; len <<= 1) {
        double ang = 2 * (inv ? PI : -PI) / len;
        cpx wlen(cos(ang), sin(ang));
        for (int i = 0; i < n; i += len) {
            cpx w(1);
            for (int j = 0; j < len >> 1; j++) {
                int x = i | j;
                int y = x | (len >> 1);
                cpx even = v[x], odd = v[y] * w;
                v[x] = even + odd;
                v[y] = even - odd;
                w *= wlen;
            }
        }
    }
    if (inv) {
        for (auto& x : v) {
            x /= n;
        }
    }
}
 
vector<int> operator*(vector<int>& a, vector<int>& b) {
    vector<cpx> fa(all(a)), fb(all(b));
    int n = max(sz(a), sz(b));
    n = 1 << (1 + __lg(n) + !!(n & (n - 1)));
    fa.resize(n); fft(fa, false);
    fb.resize(n); fft(fb, false);
    for (int i = 0; i < n; i++) {
        fa[i] *= fb[i];
    }
    fft(fa, true);
    vector<int> ret(n);
    for (int i = 0; i < n; i++) {
        ret[i] = round(fa[i].real());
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
 
 
 
 
 
 
 
 
 
 
    int n, root; cin >> n >> root;
    --root;
    vector<vector<int>> adj(n);
    for (int i = 1; i < n; i++) {
        int a, b; cin >> a >> b;
        --a, --b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
 
    vector<int> a(300300);
 
    function<void(int, int, int)> dfs = [&](int cur, int p, int d) {
        bool leaf = true;
 
        for (auto nxt : adj[cur]) {
            if (nxt != p) {
                leaf = false;
                dfs(nxt, cur, d + 1);
            }
        }
 
        if (leaf) {
            a[d]++;
        }
    };
 
 
 
    dfs(root, -1, 0);
 
    auto r = a * a;
 
    int Q; cin >> Q;
 
    const int mod = int(1e9) + 7;
 
    for (int i = 1; i < sz(r); i++) {
        r[i] += r[i - 1];
        r[i] %= mod;
    }
 
    while (Q--) {
        int L, R; cin >> L >> R;
 
        int res = r[R] - r[L - 1];
        res += mod;
        res %= mod;
 
        cout << res << '\n';
    }
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
    return 0;
}

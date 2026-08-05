#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
#ifdef LOCAL
template<typename T1, typename T2>
ostream &operator<<(ostream &os, pair<T1, T2> p) {
    return os << '(' << p.first << ' ' << p.second << ')';
}
template<typename T, size_t N> struct tuplePrinter {
    static ostream &print(ostream &os, T t) { return tuplePrinter<T, N - 1>::print(os, t) << ' ' << get<N - 1>(t); }
};
template<typename T> struct tuplePrinter<T, 1> {
    static ostream &print(ostream &os, T t) { return os << get<0>(t); }
};
template<typename ...args> ostream &print_tuple(ostream &os, tuple<args...> t) {
    return tuplePrinter<decltype(t), sizeof...(args)>::print(os << '(', t) << ')';
}
template<typename ...args> ostream &operator<<(ostream &os, const tuple<args...> t) {
    return print_tuple(os, t);
}
template<typename T1, typename T2, typename T3>
ostream &operator<<(ostream &os, priority_queue<T1, T2, T3> v) {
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
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;







const int mod = int(1e9) + 7;



void add(int &x, int y) {
    x += y;
    if (x >= mod) {
        x -= mod;
    }
    if (x < 0) {
        x += mod;
    }
}

struct Matrix {
    vector<vector<int>> A;
    Matrix(int n): A(n, vector<int>(n)) {}

    vector<int> &operator[](int i) {
        return A[i];
    }

    Matrix operator+(Matrix &B) {
        int n = sz(A);
        Matrix ret(n);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                ret[i][j] = A[i][j];
                add(ret[i][j], B[i][j]);
            }
        }
        return ret;
    }

    void operator+=(Matrix &B) {
        int n = sz(A);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                add(A[i][j], B[i][j]);
            }
        }
    }

    Matrix operator*(Matrix &B) {
        int n = sz(A);
        Matrix ret(n);
        for (int i = 0; i < n; i++) {
            for (int k = 0; k < n; k++) {
                ll t = A[i][k];
                for (int j = 0; j < n; j++) {
                    add(ret[i][j], t * B[k][j] % mod);
                }
            }
        }
        return ret;
    }

    void POW(int b) {
        Matrix &a = *this;
        int n = sz(A);
        Matrix ret(n);
        for (int i = 0; i < n; i++) {
            ret[i][i] = 1;
        }
        for (; b; b >>= 1, a = a * a) {
            if (b & 1) {
                ret = ret * a;
            }
        }
        swap(a, ret);
    }
};

const int MAXN = 200200;


int fact[MAXN], inv[MAXN], fact_inv[MAXN];
// int pw[MAXN], pw_inv[MAXN];

void init() {
    fact[0] = fact[1] = inv[1] = fact_inv[0] = fact_inv[1] = 1;
    for (int i = 2; i < MAXN; i++) {
        fact[i] = ll(fact[i - 1]) * i % mod;
        inv[i] = ll(inv[mod % i]) * (mod - mod / i) % mod;
        fact_inv[i] = ll(fact_inv[i - 1]) * inv[i] % mod;
    }
    // pw[0] = pw_inv[0] = 1;
    // for (int i = 1; i < MAXN; i++) {
        // pw[i] = ll(pw[i - 1]) * 2 % mod;
        // pw_inv[i] = ll(pw_inv[i - 1]) * inv[2] % mod;
    // }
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



    // init();


    int n, m; cin >> n >> m;

    Matrix mat(5);
    array<int, 5> arr = { 0,0,0,0,0 };
    while (m--) {
        int x; cin >> x;
        --x;
        ++arr[x];
    }

    for (int j = 0; j < 5; j++) {
        mat[0][j] = arr[j];
    }
    for (int j = 0; j < 4; j++) {
        mat[j + 1][j] = 1;
    }

    mat.POW(n);

    cout << mat[0][0] << '\n';



















    return 0;
}
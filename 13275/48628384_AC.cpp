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













using hsh = pair<unsigned, unsigned>;

using ull = unsigned long long;

const unsigned mod = (1LL << 31) - 1;

int POW(int a, int b) {
    int ret = 1;
    for (; b; b >>= 1, a = a * a % mod) {
        // debug(b);
        if (b & 1) {
            ret = ret * a % mod;
        }
    }

    return ret;
}

hsh operator+(hsh i, hsh j) {
    i.first = (i.first + j.first) % mod;
    i.second = (i.second + j.second) % mod;
    return i;
}

hsh operator-(hsh i, hsh j) {
    i.first = (i.first - j.first + mod) % mod;
    i.second = (i.second - j.second + mod) % mod;
    return i;
}

hsh operator*(hsh i, hsh j) {
    i.first = ull(i.first) * j.first % mod;
    i.second = ull(i.second) * j.second % mod;
    return i;
}

hsh operator*(hsh i, int j) {
    i.first = ull(i.first) * j % mod;
    i.second = ull(i.second) * j % mod;
    return i;
}



const hsh I = hsh(127, 131);
const hsh R = hsh(304367761, 1344226405);


hsh inv_pw[100100];

signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);


    inv_pw[0] = hsh(1, 1);
    for (int i = 1; i < 100100; i++) {
        inv_pw[i] = inv_pw[i - 1] * R;
    }


    string s; cin >> s;
    int n = sz(s);

    auto getpfx = [&](string& s)->vector<hsh> {
        vector<hsh> pfx(n);
        hsh cur = hsh(1, 1);
        pfx[0] = hsh(s[0], s[0]);

        for (int i = 1; i < n; i++) {
            debug(i);
            cur = cur * I;
            pfx[i] = pfx[i - 1] + cur * s[i];
        }

        return pfx;
    };

    auto pfx = getpfx(s);
    reverse(all(s));
    auto revpfx = getpfx(s);

    auto gethsh = [&](vector<hsh>& pfx, int l, int r)->hsh {
        // 나누기를 해야한다

        debug(l);
        hsh ret = pfx[r];
        if (l > 0) {
            ret = ret - pfx[l - 1];
        }

        ret = ret * inv_pw[l];

        return ret;
    };

    debug("HI");

    int res = 0;


    for (int i = 0; i < 2 * n - 1; i++) {
        debug(i);
        int j = i / 2;
        // if (i % 2 == 0) {
            // j를 중심으로 하는 팰린드롬
            // [j - mid, j + mid]
            // 1부터
            // min(j, n-1-j);
        // }
        // else {
            // j = 0
            // [j - mid + 1, j + mid]
            // 1부터
            // min(j+1, n-1-j);
        // }

        int here = 0;

        for (int le = 1, ri = min(j + (i % 2 != 0), n - 1 - j); le <= ri;) {
            int mid = (le + ri) >> 1;

            int l = j - mid + (i % 2 != 0);
            int r = j + mid;

            // [l,r]을 비교하면 된다

            if (gethsh(pfx, l, r) == gethsh(revpfx, n - 1 - r, n - 1 - l)) {
                here = mid;
                le = mid + 1;
            }
            else {
                ri = mid - 1;
            }
        }

        if (i % 2 == 0) {
            res = max(res, 1 + here * 2);
        }
        else {
            res = max(res, here * 2);
        }
    }


    cout << res << '\n';























    return 0;
}
// #pragma GCC optimize("Ofast")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
// #include<ext/rope>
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








const int MAXN = 200200;


using namespace __gnu_pbds;
using hsh = pair<signed, signed>;
const ll mod = -1 ^ 1 << 31;
const hsh H = hsh(127, 131);

struct myhash {
    size_t operator()(const hsh p) const {
        return hash<ll>()(ll(p.first) << 32 | p.second);
    };
};

inline signed MOD(ll x) {
    x = (x >> 31) + (x & mod);
    return (x >> 31) + (x & mod);
}

hsh operator+(hsh l, hsh r) {
    l = hsh(MOD(ll(l.first) + r.first), MOD(ll(l.second) + r.second));
    return l;
}

void operator+=(hsh &l, hsh r) {
    l = hsh(MOD(ll(l.first) + r.first), MOD(ll(l.second) + r.second));
}

hsh operator-(hsh l, hsh r) {
    l = hsh(MOD(l.first - r.first), MOD(l.second - r.second));
    return l;
}

void operator-=(hsh &l, hsh r) {
    l = hsh(MOD(l.first - r.first), MOD(l.second - r.second));
}

hsh operator*(hsh l, hsh r) {
    l = hsh(MOD(ll(l.first) * r.first), MOD(ll(l.second) * r.second));
    return l;
}

void operator*=(hsh &l, hsh r) {
    l = hsh(MOD(ll(l.first) * r.first), MOD(ll(l.second) * r.second));
}

hsh pw[MAXN];

void init() {
    pw[0] = hsh(1, 1);
    for (int i = 1; i < MAXN; i++) {
        pw[i] = pw[i - 1] * H;
    }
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


    int n;
    string s;
    cin >> n >> s;

    int res = 0;
    for (int le = 1, ri = n - 1; le <= ri;) {
        int mid = (le + ri) / 2;

        vector<hsh> v;

        hsh h = hsh(0, 0);

        for (int i = 0, j = -1;;) {
            debug(h);
            while (j - i + 1 < mid) {
                ++j;
                h += pw[mid - (j - i + 1)] * hsh(s[j], s[j]);
            }
            v.push_back(h);

            if (j == n - 1) {
                break;
            }

            h -= pw[mid - 1] * hsh(s[i], s[i]);
            h *= H;
            ++i;
        }

        sort(all(v));

        bool ok = false;
        for (int i = 1; i < sz(v); i++) {
            if (v[i] == v[i - 1]) {
                ok = true;
                break;
            }
        }

        if (ok) {
            res = mid;
            le = mid + 1;
        }
        else {
            ri = mid - 1;
        }
    }






    cout << res << '\n';

















    return 0;
}
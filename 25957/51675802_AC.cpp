#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>

// #define int ll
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





using namespace __gnu_pbds;

// using myset = gp_hash_table<string, null_type>;





using hsh = pair<signed, signed>;
const ll mod = -1 ^ 1 << 31;
const hsh id = hsh(127, 131);

struct myhash {
    size_t operator()(hsh p) const {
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

const int MAXN = 200200;

hsh pw[MAXN];

void init() {
    pw[0] = hsh(1, 1);
    for (int i = 1; i < MAXN; i++) {
        pw[i] = pw[i - 1] * id;
    }
}



using mymap = gp_hash_table<hsh, string, myhash>;



signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);



    init();


    int n; cin >> n;



    unordered_map<string, string> mp;
    // unordered_map<hsh, string> mp;
    // mymap mp;

    for (int i = 0; i < n; i++) {
        string s; cin >> s;
        if (sz(s) > 3) {
            string t(sz(s) - 2, 0);
            for (int j = 0, k = 1; j < sz(s) - 2; j++, k++) {
                t[j] = s[k];
            }

            sort(all(t));

            mp[string(1, s[0]) + t + string(1, s.back())] = s;

        }
    }




    int m; cin >> m;
    while (m--) {
        string s; cin >> s;
        if (sz(s) <= 3) {
            cout << s << ' ';
        }
        else {
            string t(sz(s) - 2, 0);
            for (int j = 0, k = 1; j < sz(s) - 2; j++, k++) {
                t[j] = s[k];
            }

            sort(all(t));

            cout << mp[string(1, s[0]) + t + string(1, s.back())] << ' ';
        }
    }
    cout << '\n';















    return 0;
}
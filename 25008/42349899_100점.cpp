// #pragma GCC optimize("Ofast")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
// #include<ext/pb_ds/assoc_container.hpp>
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
template<typename T, size_t N> struct tuplePrinter {
    static ostream &print(ostream &os, T t) { return tuplePrinter<T, N - 1>::print(os, t) << ' ' << get<N - 1>(t); }
};
template<typename T> struct tuplePrinter<T, 1> {
    static ostream &print(ostream &os, T t) { return os << get<0>(t); }
};
template<typename... args> ostream &print_tuple(ostream &os, tuple<args...> t) {
    return tuplePrinter<decltype(t), sizeof...(args)>::print(os << "(", t) << ")";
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

int sprv[1001001];
int tprv[1001001];
int ss[26];
int tt[26];
int fail[1001001];

signed findP(char s[], char t[], signed n, signed m) {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif

    memset(ss, -1, sizeof(ss));
    memset(tt, -1, sizeof(tt));

    for (int i = 0; i < n; i++) {
        int j = s[i] - 'a';
        if (ss[j] == -1) {
            sprv[i] = -1;
        }
        else {
            sprv[i] = i - ss[j];
        }
        ss[j] = i;
        debug(i, sprv[i]);
    }

    for (int i = 0; i < m; i++) {
        int j = t[i] - 'a';
        if (tt[j] == -1) {
            tprv[i] = -1;
        }
        else {
            tprv[i] = i - tt[j];
        }
        tt[j] = i;
        debug(i, tprv[i]);
    }

    auto is_equal = [&](int i, int j) {
        int ii = tprv[i];
        if (ii > j) {
            ii = -1;
        }
        return ii == tprv[j];
    };

    for (int i = 1, j = 0; i < m; i++) {
        while (j && is_equal(i, j) == false) {
            j = fail[j - 1];
        }
        if (is_equal(i, j)) {
            fail[i] = ++j;
        }
    }

    auto is_equal2 = [&](int i, int j) {
        int ii = sprv[i];
        if (ii > j) {
            ii = -1;
        }
        return ii == tprv[j];
    };

    int ret = 0;

    for (int i = 0, j = 0; i < n; i++) {
        while (j && is_equal2(i, j) == false) {
            j = fail[j - 1];
        }
        debug(i, j);
        if (is_equal2(i, j)) {
            if (j == m - 1) {
                j = fail[j];
                ++ret;
            }
            else {
                ++j;
            }
        }
    }


    return ret;
}
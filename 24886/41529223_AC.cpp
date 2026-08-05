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





















signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n, s, k, h; cin >> n >> s >> k >> h;
    string a; cin >> a;

    vector<int> used(n);

    int res = 0;


    for (int i = 0; i < n - 2; i++) {
        if (a[i] == 'S' && a[i + 1] == 'K' && a[i + 2] == 'H') {
            ++res;
            used[i] = used[i + 1] = used[i + 2] = 1;
        }
    }


    for (int i = 0; i < n - 1; i++) {
        if (used[i] || used[i + 1]) {
            continue;
        }
        if (h > 0 && a[i] == 'S' && a[i + 1] == 'K') {
            ++res;
            --h;
            used[i] = used[i + 1] = 1;
        }
        if (k > 0 && a[i] == 'S' && a[i + 1] == 'H') {
            ++res;
            --k;
            used[i] = used[i + 1] = 1;
        }
        if (s > 0 && a[i] == 'K' && a[i + 1] == 'H') {
            ++res;
            --s;
            used[i] = used[i + 1] = 1;
        }
    }


    array<int, 3> cnt = { 0,0,0 };

    for (int i = 0; i < n; i++) {
        if (used[i]) {
            continue;
        }

        if (a[i] == 'S') {
            ++cnt[0];
        }
        if (a[i] == 'K') {
            ++cnt[1];
        }
        if (a[i] == 'H') {
            ++cnt[2];
        }
    }


    int t = min({ k,h,cnt[0] });

    int tmp = res;

    for (int tt = 0; tt <= t; tt++) {
        int cur = tmp + tt;

        int ss = s, kk = k, hh = h;
        kk -= tt;
        hh -= tt;

        // k에 sh 붙이기

        int m = min({ cnt[1], ss, hh });

        cur += m;

        ss -= m;
        hh -= m;

        m = min({ cnt[2], ss, kk });

        cur += m;

        ss -= m;
        kk -= m;


        cur += min({ ss,kk,hh });











        res = max(res, cur);
    }















    cout << res << '\n';




    return 0;
}
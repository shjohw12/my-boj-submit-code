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
template<typename ...args> ostream &print_tuple(ostream &os, tuple<args...> t) {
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























signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);







    int n; cin >> n;
    map<int, int> lr, rl;
    set<pair<int, int>> se;

    for (int i = 0; i < n; i++) {
        int l, r; cin >> l >> r;
        se.emplace(l, r);
        auto it = lr.find(l);
        if (it == lr.end()) {
            lr[l] = r;
        }
        else {
            lr[l] = max(lr[l], r);
        }

        it = rl.find(r);
        if (it == rl.end()) {
            rl[r] = l;
        }
        else {
            rl[r] = min(rl[r], l);
        }
    }

    debug(lr, rl);

    int Q; cin >> Q;
    while (Q--) {
        int l, r; cin >> l >> r;
        if (se.find(pair<int, int>(l, r)) != se.end()) {
            cout << 1 << '\n';
        }
        else {
            auto it = lr.find(l);
            auto jt = rl.find(r);
            if (it != lr.end() && it->second >= r && jt != rl.end() && jt->second <= l) {
                cout << 2 << '\n';
            }
            else {
                cout << -1 << '\n';
            }
        }
    }








































    return 0;
}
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






    int n, m; cin >> n >> m;

    vector<pair<int, int>> v(m);

    set<int> se;
    for (int i = 2 * n; i >= 1; i--) {
        se.insert(i);
    }

    for (int i = 0; i < m; i++) {
        char a; string b; int c;
        cin >> a >> b >> c;
        v[i] = pair(a == 'A' ? 0 : 1, c);
        se.erase(c);
    }

    reverse(all(v));

    priority_queue<int, vector<int>, greater<int>> block[2];

    vector<string> res(2 * n);

    bool ok = true;

    for (int t = 0; t < 2 * n; t++) {
        res[t].push_back('A' + t % 2);
        if (sz(v) && v.back().first % 2 == t % 2) {
            block[t % 2].push(v.back().second);
            res[t] += " BLOCK ";
            res[t] += to_string(v.back().second);
            v.pop_back();
        }
        else {
            if (sz(block[(t % 2) ^ 1]) == 0) {
                ok = false;
                break;
            }
            auto it = se.lower_bound(block[(t % 2) ^ 1].top());
            if (it == se.end()) {
                ok = false;
                break;
            }
            block[t % 2].push(*it);
            block[(t % 2) ^ 1].pop();
            res[t] += " CHAIN ";
            res[t] += to_string(*it);
            se.erase(it);
        }
    }



    if (ok == false) {
        cout << "NO" << '\n';
    }
    else {
        cout << "YES" << '\n';
        for (auto &x : res) {
            cout << x << '\n';
        }
    }






































    return 0;
}
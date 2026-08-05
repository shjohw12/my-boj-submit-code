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























signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);








    int TC; cin >> TC;
    while (TC--) {
        int n, m; cin >> n >> m;

        vector<vector<int>> v(m);

        for (int x = 0; x < m; x++) {
            int k; cin >> k;
            v[x].resize(k);

            for (auto &c : v[x]) {
                cin >> c;
                --c;
            }
        }

        set<pair<int, int>> inner;
        set<pair<int, int>> upper;
        set<pair<int, int>> lower;

        vector<int> now(n);

        vector<int> stk;

        bool ok = true;

        for (int x = 0; x < m; x++) {
            debug(x);

            set<int> se;

            for (int i = 0; i < n; i++) {
                if (now[i] == 1) {
                    se.insert(i);
                }
            }

            for (auto c : v[x]) {
                if (se.count(c)) {
                    se.erase(c);
                }

                if (now[c] == 0) {
                    now[c] = 1;
                }
                if (now[c] == 2) {
                    ok = false;
                    break;
                }

                if (sz(stk) && stk.back() == c) {
                    stk.pop_back();
                }
                else {
                    stk.push_back(c);
                }
            }

            if (sz(stk) != 0) {
                ok = false;
            }

            if (ok == false) {
                debug(x);
                break;
            }

            for (auto c : se) {
                now[c] = 2;
            }

            vector<int> vis(n);

            debug("HI");

            set<pair<int, int>> sss;

            for (int i = 0; i < sz(v[x]); i++) {
                int c = v[x][i];
                if (vis[c]) {
                    continue;
                }

                vis[c] = 1;

                int j = i;
                while (j + 1 < sz(v[x]) && v[x][j + 1] != v[x][i]) {
                    ++j;
                }

                for (int it = i + 1; it <= j; it++) {
                    int out = c;
                    int in = v[x][it];

                    sss.insert(pair(out, in));

                    if (inner.count(pair(in, out))) {
                        ok = false;
                    }
                    if (upper.count(pair(in, out))) {
                        ok = false;
                    }
                    if (upper.count(pair(out, in))) {
                        ok = false;
                    }
                    if (lower.count(pair(in, out))) {
                        ok = false;
                    }
                    if (lower.count(pair(out, in))) {
                        ok = false;
                    }


                    if (ok == false) {
                        debug("hhhhh");
                        break;
                    }

                    inner.insert(pair(out, in));
                }

                if (ok == false) {
                    break;
                }

                for (int it = j + 2; it < sz(v[x]); it++) {
                    int low = c;
                    int high = v[x][it];

                    if (sss.count(pair(low, high))) {
                        continue;
                    }
                    if (sss.count(pair(high, low))) {
                        continue;
                    }

                    if (inner.count(pair(low, high))) {
                        ok = false;
                    }
                    if (inner.count(pair(high, low))) {
                        ok = false;
                    }
                    if (lower.count(pair(low, high))) {
                        ok = false;
                    }
                    if (upper.count(pair(high, low))) {
                        ok = false;
                    }

                    debug(low, high);

                    if (ok == false) {
                        debug(i, j);
                        debug("hhhhh");
                        break;
                    }

                    lower.insert(pair(high, low));
                    upper.insert(pair(low, high));
                }

                if (ok == false) {
                    break;
                }

            }

            if (ok == false) {
                break;
            }



        }




        cout << (ok ? "YES" : "NO") << '\n';























    }







































    return 0;
}
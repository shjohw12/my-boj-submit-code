// #pragma GCC optimize("Ofast")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
// #include<ext/rope>
// #define int ll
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

















int A[3][200200];

set<pi> se[200200];



signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n, m; cin >> n >> m;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> A[i][j];
        }
    }

    if (n == 2) {
        vector<pi> v(m);
        for (int i = 0; i < m; i++) {
            v[i] = pi(A[0][i], A[1][i]);
        }

        sort(all(v));

        vector<int> stk;

        for (auto [_, x] : v) {
            auto it = lower_bound(all(stk), x);

            if (it == stk.end()) {
                stk.push_back(x);
            }
            else {
                *it = x;
            }
        }

        cout << sz(stk) << '\n';
    }
    else {
        vector<pair<int, pi>> v(m);
        for (int i = 0; i < m; i++) {
            v[i] = pair(A[0][i], pi(A[1][i], A[2][i]));
        }

        sort(all(v));

        int mx = 0;

        se[0].emplace(minf, minf);

        for (auto [_, p] : v) {
            debug(p);

            debug(se[1]);
            debug(se[2]);
            debug(se[3]);

            int here = -1;

            for (int le = 0, ri = mx; le <= ri;) {
                int mid = (le + ri) / 2;

                auto it = se[mid].lower_bound(pi(p.first, 0));

                if (it != se[mid].begin()) {
                    --it;
                    if (it->second < p.second) {
                        here = mid;
                        le = mid + 1;
                    }
                    else {
                        ri = mid - 1;
                    }
                }
                else {
                    ri = mid - 1;
                }
            }

            assert(here != -1);

            // here + 1에 들어간다

            auto it = se[here + 1].lower_bound(pi(p.first, 0));

            while (it != se[here + 1].end()) {
                // if (p.second == 13) {
                //     debug(it->first, it->second);
                // }

                if (it->second > p.second) {
                    it = se[here + 1].erase(it);
                }
                else {
                    break;
                }
            }

            if (it != se[here + 1].begin() && prev(it)->second < p.second) {

            }
            else {
                se[here + 1].insert(p);
            }

            mx = max(mx, here + 1);
        }


        cout << mx << '\n';
    }






















    return 0;
}
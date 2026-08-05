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









struct Sa {
    int n;
    vector<int> sa, rnk, rnk_nxt, idx, cnt, lcp;

    Sa(string s) : n(sz(s)), sa(n), rnk(2 * n), rnk_nxt(2 * n), idx(n), cnt(max(n, int(128)) + 1), lcp(n) {
        for (int i = 0; i < n; i++) {
            sa[i] = i;
            rnk[i] = s[i];
        }
        for (int d = 1;; d <<= 1) {
            fill(all(cnt), 0);
            for (int i = 0; i < n; i++) {
                ++cnt[rnk[i + d]];
            }
            for (int i = 1; i < sz(cnt); i++) {
                cnt[i] += cnt[i - 1];
            }
            for (int i = n - 1; i >= 0; i--) {
                idx[--cnt[rnk[i + d]]] = i;
            }
            fill(all(cnt), 0);
            for (int i = 0; i < n; i++) {
                ++cnt[rnk[i]];
            }
            for (int i = 1; i < sz(cnt); i++) {
                cnt[i] += cnt[i - 1];
            }
            for (int i = n - 1; i >= 0; i--) {
                sa[--cnt[rnk[idx[i]]]] = idx[i];
            }
            rnk_nxt[sa[0]] = 1;
            for (int i = 1; i < n; i++) {
                rnk_nxt[sa[i]] = rnk_nxt[sa[i - 1]] + (rnk[sa[i - 1]] != rnk[sa[i]] || rnk[sa[i - 1] + d] != rnk[sa[i] + d]);
            }
            swap(rnk, rnk_nxt);
            if (rnk[sa[n - 1]] == n) {
                break;
            }
        }
        for (int i = 0; i < n; i++) {
            --rnk[i];
        }
        for (int i = 0, k = 0; i < n; i++) {
            if (rnk[i] != n - 1) {
                int j = sa[rnk[i] + 1];
                while (i + k < n && j + k < n && s[i + k] == s[j + k]) {
                    ++k;
                }
                lcp[rnk[i]] = k ? k-- : 0;
            }
        }
    }
};





int table[20][200200];


int rmq(int l, int r) {
    int lg = __lg(r - l + 1);
    return min(table[lg][l], table[lg][r - (1 << lg) + 1]);
}



signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);








    string s; cin >> s;
    Sa sa(s);



    int q = 0, p = 1;

    int n = sz(s);

    for (int i = 0; i < n - 1; i++) {
        table[0][i] = sa.lcp[i];
    }
    for (int i = 1; i < 20; i++) {
        for (int j = 0; j < n - 1; j++) {
            table[i][j] = table[i - 1][j];
            if (j + (1 << (i - 1)) < n - 1) {
                table[i][j] = min(table[i][j], table[i - 1][j + (1 << (i - 1))]);
            }
        }
    }

    vector<pi> stk;
    vector<set<int>> set_stk;

    for (int i = 0; i < n; i++) {
        stk.emplace_back(i, i);
        set<int> se;
        se.insert(sa.sa[i]);
        set_stk.emplace_back(se);

        while (sz(stk) >= 3) {
            int l = stk[sz(stk) - 3].first;
            int r = stk[sz(stk) - 2].second;

            int L = stk[sz(stk) - 2].first;
            int R = stk.back().second;

            if (rmq(l, r - 1) > rmq(L, R - 1)) {
                int qq = rmq(l, r - 1);
                int pp = inf;

                stk[sz(stk) - 3] = pi(stk[sz(stk) - 3].first, stk[sz(stk) - 2].second);

                auto &L = set_stk[sz(stk) - 3];
                auto &R = set_stk[sz(stk) - 2];

                if (sz(R) < sz(L)) {
                    for (auto x : R) {
                        auto it = L.lower_bound(x);
                        if (it != L.end()) {
                            pp = min(pp, *it - x);
                        }
                        if (it != L.begin()) {
                            --it;
                            pp = min(pp, x - *it);
                        }
                        L.insert(x);
                    }
                }
                else {
                    for (auto x : L) {
                        auto it = R.lower_bound(x);
                        if (it != R.end()) {
                            pp = min(pp, *it - x);
                        }
                        if (it != R.begin()) {
                            --it;
                            pp = min(pp, x - *it);
                        }
                        R.insert(x);
                    }
                    swap(L, R);
                }


                swap(stk[sz(stk) - 2], stk.back());
                swap(set_stk[sz(stk) - 2], set_stk.back());

                stk.pop_back();
                set_stk.pop_back();

                if (ll(q) * pp < ll(qq) * p) {
                    tie(p, q) = pair(pp, qq);
                }
            }
            else {
                break;
            }
        }
    }



    while (sz(stk) >= 2) {
        int l = stk[sz(stk) - 2].first;
        int r = stk.back().second;

        int qq = rmq(l, r - 1);
        int pp = inf;

        stk[sz(stk) - 2].second = stk.back().second;

        auto &L = set_stk[sz(stk) - 2];
        auto &R = set_stk[sz(stk) - 1];

        if (sz(R) < sz(L)) {
            for (auto x : R) {
                auto it = L.lower_bound(x);
                if (it != L.end()) {
                    pp = min(pp, *it - x);
                }
                if (it != L.begin()) {
                    --it;
                    pp = min(pp, x - *it);
                }
                L.insert(x);
            }
        }
        else {
            for (auto x : L) {
                auto it = R.lower_bound(x);
                if (it != R.end()) {
                    pp = min(pp, *it - x);
                }
                if (it != R.begin()) {
                    --it;
                    pp = min(pp, x - *it);
                }
                R.insert(x);
            }
            swap(L, R);
        }


        swap(stk[sz(stk) - 2], stk.back());
        swap(set_stk[sz(stk) - 2], set_stk.back());

        stk.pop_back();
        set_stk.pop_back();

        if (ll(q) * pp < ll(qq) * p) {
            tie(p, q) = pair(pp, qq);
        }
    }



    int g = gcd(p, q);
    q /= g, p /= g;
    cout << p + q << '/' << p << '\n';












    return 0;
}
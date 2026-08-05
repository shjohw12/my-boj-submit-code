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





















signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n; cin >> n;
    vector<pi> A(n);

    for (int i = 0; i < n; i++) {
        int x, r; cin >> x >> r;
        A[i] = pi(x - r, x + r);
    }

    sort(all(A), [](pi l, pi r) {
        if (l.first != r.first) {
            return l.first < r.first;
        }
        return l.second > r.second;
    });


    int res = n + 1;


    using P = pair<pi, pi>;

    vector<P> stk;
    stk.emplace_back(A[0], A[0]);


    for (int i = 1; i < n; i++) {
        auto [l, r] = A[i];

        debug(stk);

        while (sz(stk) && l > stk.back().first.second) {
            stk.pop_back();
        }
        debug(stk);

        if (sz(stk) && l == stk.back().first.second) {
            if (sz(stk) >= 2 && stk.back().first.second == stk[sz(stk) - 2].second.second) {
                stk.pop_back();
            }

            stk.back().first.second = r;
            stk.back().second = A[i];
            if (sz(stk) >= 2 && stk.back().first == stk[sz(stk) - 2].second) {
                ++res;
                // stk.pop_back();
            }
        }
        else {
            stk.emplace_back(A[i], A[i]);
        }
        debug(stk);
    }



    cout << res << '\n';
















    return 0;
}
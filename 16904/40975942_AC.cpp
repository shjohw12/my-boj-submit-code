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















vector<int> v[4 * 500500];
vector<int> basis;

int res[500500];


void update(int nidx, int st, int en, int le, int ri, int x) {
    debug(nidx, st, en);
    if (st > ri || en < le || le > ri) {
        return;
    }
    if (le <= st && en <= ri) {
        v[nidx].push_back(x);
        return;
    }
    int mid = (st + en) / 2;
    update(nidx * 2, st, mid, le, ri, x);
    update(nidx * 2 + 1, mid + 1, en, le, ri, x);
}



void solve(int nidx, int st, int en) {
    int cnt = 0;
    for (auto x : v[nidx]) {
        for (auto b : basis) {
            if ((b ^ x) < x) {
                x ^= b;
            }
        }
        if (x != 0) {
            ++cnt;
            basis.push_back(x);
        }
    }


    if (st == en) {
        int ans = 0;
        for (auto x : basis) {
            if ((x ^ ans) > ans) {
                ans ^= x;
            }
        }
        res[st] = ans;
        while (cnt--) {
            basis.pop_back();
        }
        return;
    }
    int mid = (st + en) / 2;
    solve(nidx * 2, st, mid);
    solve(nidx * 2 + 1, mid + 1, en);
    while (cnt--) {
        basis.pop_back();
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






    int n; cin >> n;
    set<pi> se;
    vector<tuple<int, int, int>> live;
    for (int i = 0; i < n; i++) {
        int x; cin >> x;
        if (x > 0) {
            se.emplace(x, i);
        }
        else {
            auto it = se.lower_bound(pi(-x, 0));
            live.emplace_back(it->second, i - 1, -x);
            se.erase(it);
        }
    }

    auto it = se.begin();
    while (it != se.end()) {
        live.emplace_back(it->second, n - 1, it->first);
        ++it;
    }


    for (auto [l, r, x] : live) {
        update(1, 0, n - 1, l, r, x);
    }

    solve(1, 0, n - 1);


    for (int i = 0; i < n; i++) {
        cout << res[i] << '\n';
    }























    return 0;
}
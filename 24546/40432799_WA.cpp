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






    int n, k, H, W, D; cin >> n >> k >> H >> W >> D;

    vector<tuple<int, int, int>> sweep[100100];

    for (int i = 0; i < n; i++) {
        int b, t, le, ri; cin >> b >> t >> le >> ri;
        sweep[le].emplace_back(0, b, t);
        sweep[ri].emplace_back(1, b, t);
    }


    int res = 0;

    vector<int> ans(400);
    vector<int> a(100100);
    vector<int> lv(400);
    vector<vector<int>> cnt(400, vector<int>(100100));




    for (int x = 1; x <= 100'000; x++) {
        sort(all(sweep[x]));


        int i = -1;

        // 생김
        while (i + 1 < sz(sweep[x]) && get<0>(sweep[x][i + 1]) == 0) {
            ++i;
            auto [_, b, t] = sweep[x][i];
            debug(0, _);

            while (b % 300 != 0 && b <= t) {
                if (cnt[b / 300][a[b] + lv[b / 300]] >= k) {
                    --ans[b / 300];
                }
                --cnt[b / 300][a[b] + lv[b / 300]];
                ++a[b];
                ++cnt[b / 300][a[b] + lv[b / 300]];
                if (cnt[b / 300][a[b] + lv[b / 300]] >= k) {
                    ++ans[b / 300];
                }
                ++b;
            }
            while (t % 300 != 299 && b <= t) {
                if (cnt[t / 300][a[t] + lv[t / 300]] >= k) {
                    --ans[t / 300];
                }
                --cnt[t / 300][a[t] + lv[t / 300]];
                ++a[t];
                ++cnt[t / 300][a[t] + lv[t / 300]];
                if (cnt[t / 300][a[t] + lv[t / 300]] >= k) {
                    ++ans[t / 300];
                }
                --t;
            }
            while (b <= t) {
                ++lv[b / 300];
                ans[b / 300] += cnt[b / 300][lv[b / 300] + k];
                b += 300;
            }

        }

        if (W - D <= x && x <= W + D) {
            int l = max(1LL, H - D);
            int r = min(100'000LL, H + D);
            int cur = 0;
            while (l % 300 != 0 && l <= r) {
                cur += a[l] + lv[l / 300] >= k;
                ++l;
            }
            while (r % 300 != 299 && l <= r) {
                debug(r);
                cur += a[r] + lv[r / 300] >= k;
                --r;
            }
            while (l <= r) {
                cur += ans[l / 300];
                l += 300;
            }
            res += cur;
        }


        // 없어짐
        while (i + 1 < sz(sweep[x])) {
            ++i;
            auto [_, b, t] = sweep[x][i];
            debug(1, _, x);

            while (b % 300 != 0 && b <= t) {
                if (cnt[b / 300][a[b] + lv[b / 300]] >= k) {
                    --ans[b / 300];
                }
                --cnt[b / 300][a[b] + lv[b / 300]];
                --a[b];
                ++cnt[b / 300][a[b] + lv[b / 300]];
                if (cnt[b / 300][a[b] + lv[b / 300]] >= k) {
                    ++ans[b / 300];
                }
                ++b;
            }
            while (t % 300 != 299 && b <= t) {
                if (cnt[t / 300][a[t] + lv[t / 300]] >= k) {
                    --ans[t / 300];
                }
                --cnt[t / 300][a[t] + lv[t / 300]];
                --a[t];
                ++cnt[t / 300][a[t] + lv[t / 300]];
                if (cnt[t / 300][a[t] + lv[t / 300]] >= k) {
                    ++ans[t / 300];
                }
                --t;
            }
            while (b <= t) {
                ans[b / 300] -= cnt[b / 300][lv[b / 300] + k];
                --lv[b / 300];
                b += 300;
            }
        }


    }






    cout << res << '\n';












    return 0;
}
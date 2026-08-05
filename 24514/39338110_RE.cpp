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



    // int cnt = 0;

    // for (int i = 1; i <= 10000000; i++) {
    //     int j = i;
    //     // int cnt = 0;
    //     while (j) {
    //         ++cnt;
    //         j /= 9;
    //     }
    // }

    // debug(cnt);
    // return 0;



    int TC, k; cin >> TC >> k;
    while (TC--) {
        int n; cin >> n;

        int here = -1;

        for (int le = 1, ri = n; le <= ri;) {
            int mid = (le + ri) / 2;

            int all = 0;

            for (int i = 1, j = 1;; i++, j *= k) {
                if (j > mid) {
                    break;
                }
                int l = j;
                int r = min(j * k - 1, mid);
                debug(l, r);
                // int cnt = (min(j * k - 1, mid) - j + 1) * i;

                int cur = (mid + 1) * (r - l + 1);
                cur -= (l + r) * (r - l + 1) / 2;
                cur *= i;

                // debug(cnt);
                all += cur;
                // all += cnt;
            }

            debug(mid, all);

            if (all < n) {
                le = mid + 1;
            }
            else {
                here = mid;
                ri = mid - 1;
            }

            // if (all > n) {
            //     ri = mid - 1;
            // }
            // else {
            //     here = mid;
            //     le = mid + 1;
            // }
        }

        assert(here != -1);

        debug(here);

        int mid = here - 1;

        for (int i = 1, j = 1;; i++, j *= k) {
            if (j > mid) {
                break;
            }
            int l = j;
            int r = min(j * k - 1, mid);
            debug(l, r);
            // int cnt = (min(j * k - 1, mid) - j + 1) * i;

            int cur = (mid + 1) * (r - l + 1);
            cur -= (l + r) * (r - l + 1) / 2;
            cur *= i;

            // debug(cnt);
            // all += cur;
            // all += cnt;
            n -= cur;
        }

        assert(n > 0);

        debug(n, here);


        // --n;

        // vector<int> v;
        // while (here) {
        //     v.push_back(here % k);
        //     here /= k;
        // }

        // debug(v);

        // reverse(all(v));

        // cout << v[n] << '\n';




        int le = 1, ri = here;
        here = -1;


        for (; le <= ri;) {
            int mid = (le + ri) / 2;

            int all = 0;

            for (int i = 1, j = 1;; i++, j *= k) {
                if (j > mid) {
                    break;
                }
                int l = j;
                int r = min(j * k - 1, mid);
                debug(l, r);
                // int cnt = (min(j * k - 1, mid) - j + 1) * i;

                all += (r - l + 1) * i;
            }

            if (all < n) {
                le = mid + 1;
            }
            else {
                here = mid;
                ri = mid - 1;
            }
        }

        assert(here != -1);

        mid = here - 1;

        for (int i = 1, j = 1;; i++, j *= k) {
            if (j > mid) {
                break;
            }
            for (int i = 1, j = 1;; i++, j *= k) {
                if (j > mid) {
                    break;
                }
                int l = j;
                int r = min(j * k - 1, mid);
                debug(l, r);
                // int cnt = (min(j * k - 1, mid) - j + 1) * i;

                n -= (r - l + 1) * i;
            }
        }


        assert(n > 0);

        debug(n, here);


        --n;

        vector<int> v;
        while (here) {
            v.push_back(here % k);
            here /= k;
        }

        debug(v);

        reverse(all(v));

        cout << v[n] << '\n';

    }






















    return 0;
}
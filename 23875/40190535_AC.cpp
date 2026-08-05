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






    int k, m, n; cin >> k >> m >> n;

    vector<pi> A(k);

    for (int i = 0; i < k; i++) {
        cin >> A[i].first >> A[i].second;
        A[i].first *= 2;
    }

    sort(all(A));

    vector<int> P(k), T(k);
    for (int i = 0; i < k; i++) {
        P[i] = A[i].first;
        T[i] = A[i].second;
    }

    vector<int> psum(k);
    psum[0] = T[0];

    for (int i = 1; i < k; i++) {
        psum[i] = psum[i - 1] + T[i];
    }

    debug(psum);

    auto getsum = [&](int l, int r) {
        int ret = psum[r];
        if (l != 0) {
            ret -= psum[l - 1];
        }
        return ret;
    };

    vector<int> F(m);

    for (int i = 0; i < m; i++) {
        cin >> F[i];
        F[i] *= 2;
    }

    sort(all(F));


    vector<int> hi(m + 1, -1);


    priority_queue<pi> pq;

    {
        int R = lower_bound(all(P), F[0]) - P.begin() - 1;
        debug(R);
        if (0 <= R) {
            pq.emplace(getsum(0, R), -1);
            debug(getsum(0, R));
        }

        int L = lower_bound(all(P), F.back()) - P.begin();
        debug(L);

        if (L <= k - 1) {
            pq.emplace(getsum(L, k - 1), -1);
            debug(getsum(L, k - 1));
        }
    }

    debug(F);

    for (int i = 1; i < m; i++) {
        // F[i - 1] ~ F[i]

        int L = lower_bound(all(P), F[i - 1]) - P.begin();
        int R = lower_bound(all(P), F[i]) - P.begin() - 1;

        int len = F[i] - F[i - 1];
        len /= 2;

        if (L <= R) {
            int all = getsum(L, R);

            int mx = minf;

            for (int j = L; j <= R; j++) {
                int x = P[j];
                int jj = upper_bound(all(P), x + len - 1) - P.begin() - 1;
                jj = min(jj, R);

                if (j <= jj) {
                    mx = max(mx, getsum(j, jj));
                }

            }

            pq.emplace(mx, i);
            hi[i] = all;

            debug(L, R, all, mx);
        }
    }


    int res = 0;

    int cnt = 0;

    while (sz(pq) && cnt < n) {
        auto [x, y] = pq.top(); pq.pop();
        debug(x, y);
        res += x;
        ++cnt;

        if (y != -1) {
            pq.emplace(hi[y] - x, -1);
        }
    }


    cout << res << '\n';






















    return 0;
}
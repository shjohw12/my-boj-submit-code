#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


struct SEG {
    int node_size, bias;
    vector<int> A;

    // SEG(int st, int en) : node_size(en - st + 1), bias(-st), A(node_size * 2 + 5) {}

    // SEG(int st, int en, auto origin) : node_size(en - st + 1), bias(-st), A(node_size * 2 + 5) {
    //     for (int i = node_size, j = st; j <= en; i++, j++) {
    //         A[i] = origin[j];
    //     }
    //     for (int i = node_size - 1; i; i--) {
    //         A[i] = A[i << 1] + A[i << 1 | 1];
    //     }
    // }

    int solve(int le, int ri) {
        int ret = inf;
        for (le += node_size + bias, ri += node_size + bias; le <= ri; le >>= 1, ri >>= 1) {
            if (le & 1) {
                ret = min(ret, A[le]);
                ++le;
            }
            if (~ri & 1) {
                ret = min(ret, A[ri]);
                --ri;
            }
        }
        return ret;
    }

    void update(int idx, int val) {
        A[idx += node_size + bias] = val;

        // A[idx += node_size + bias] += val;

        for (idx >>= 1; idx; idx >>= 1) {
            A[idx] = min(A[idx << 1], A[idx << 1 | 1]);
        }
    }
};


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n, m; cin >> n >> m;
    vector<int> a(n);
    for (auto &i : a) {
        cin >> i;
    }

    sort(all(a));

    using ti = tuple<int, int, int>;

    vector<ti> seg(m);
    vector<int> rzip(1, -1);

    for (int i = 0; i < m; i++) {
        auto &[l, r, cost] = seg[i];
        cin >> l >> r >> cost;
        rzip.push_back(r);
    }
    sort(all(seg));
    sort(all(rzip));

    vector<SEG> dp(m);
    for (int i = 0; i < m; i++) {
        dp[i].node_size = sz(rzip);
        dp[i].bias = 0;
        dp[i].A.resize(sz(rzip) * 2 + 5, inf);
    }


    int res = inf;

    for (int i = 0; i < m; i++) {
        auto [l, r, cost] = seg[i];

        int x = lower_bound(all(a), l) - a.begin();

        if (x == 0) {
            dp[i].update(0, cost);
        }

        for (int j = 0; j < i; j++) {
            auto [pl, pr, pcost] = seg[j];

            if (pr >= r) {
                continue;
            }

            int y = lower_bound(all(a), pr) - a.begin();

            if (y <= x - 1) {
                continue;
            }

            int L = lower_bound(all(rzip), l) - rzip.begin();

            int C = dp[j].solve(0, L - 1);

            int R = lower_bound(all(a), r) - a.begin();

            C = max(C, max(x <= y - 1 ? cost + pcost : 0, x <= R - 1 ? cost : 0));

            int idx = lower_bound(all(rzip), pr) - rzip.begin();

            dp[i].update(idx, C);
        }

        if (r >= a.back()) {
            res = min(res, dp[i].solve(0, sz(rzip) - 1));
        }
    }

    if (res == inf) {
        res = -1;
    }


    cout << res << '\n';







    return 0;
}
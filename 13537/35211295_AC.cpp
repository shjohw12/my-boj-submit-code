#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;







signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;
    vector<pi> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i].first;
        a[i].second = i;
    }

    sort(all(a));

    int Q; cin >> Q;
    vector<tuple<int, int, int, int>> query(Q);

    for (int q = 0; q < Q; q++) {
        auto &[k, i, j, idx] = query[q];
        cin >> i >> j >> k;
        idx = q;
        --i, --j;
    }

    sort(all(query));
    reverse(all(query));

    vector<int> tree(2 * n + 5);

    auto update = [&](int idx, int val) {
        tree[idx + n] = val;
        idx += n;
        for (idx >>= 1; idx; idx >>= 1) {
            tree[idx] = tree[idx << 1] + tree[idx << 1 | 1];
        }
    };

    auto solve = [&](int le, int ri) {
        int ret = 0;
        for (le += n, ri += n; le <= ri; le >>= 1, ri >>= 1) {
            if (le & 1) {
                ret += tree[le];
                ++le;
            }
            if (~ri & 1) {
                ret += tree[ri];
                --ri;
            }
        }
        return ret;
    };



    vector<int> res(Q);

    for (auto [k, i, j, idx] : query) {
        while (sz(a) && a.back().first > k) {
            update(a.back().second, 1);
            a.pop_back();
        }
        res[idx] = solve(i, j);
    }

    for (int i = 0; i < Q; i++) {
        cout << res[i] << '\n';
    }








    return 0;
}
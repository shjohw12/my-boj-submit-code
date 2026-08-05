#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;

const int inf = 1e18;

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

#ifdef LOCAL
    freopen("output.txt", "w", stdout);
#endif

    int n, m, k; cin >> n >> m >> k;
    vector<int> arr(n);
    for (auto& x : arr) {
        cin >> x;
    }

    vector<int> tree(2 * n);
    for (int i = 0, j = n; i < n; i++, j++) {
        tree[j] = arr[i];
    }
    for (int i = n - 1; i > 0; i--) {
        tree[i] = tree[i << 1] + tree[i << 1 | 1];
    }

    auto solve = [&](int le, int ri)->int {
        le += n;
        ri += n;

        int ret = 0;

        while (le <= ri) {
            if (le & 1) {
                ret += tree[le];
                ++le;
            }
            if (~ri & 1) {
                ret += tree[ri];
                --ri;
            }
            le >>= 1, ri >>= 1;
        }

        return ret;
    };


    auto update = [&](int idx, int val)->void {
        idx += n;
        tree[idx] = val;
        idx >>= 1;
        while (idx > 0) {
            tree[idx] = tree[idx << 1] + tree[idx << 1 | 1];
            idx >>= 1;
        }
    };


    m += k;
    while (m--) {
        int a, b, c; cin >> a >> b >> c;


        if (a == 1) {
            --b;
            update(b, c);
        }
        else {
            --b, --c;
            cout << solve(b, c) << '\n';
        }
    }






    return 0;
}

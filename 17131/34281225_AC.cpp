#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



vector<int> tree[200200 * 2];
int sz;

int solve(int le, int ri, int val) {
    int ret = 0;
    for (le += sz, ri += sz; le <= ri; le >>= 1, ri >>= 1) {
        if (le & 1) {
            ret += tree[le].end() - upper_bound(all(tree[le]), val);
            ++le;
        }
        if (~ri & 1) {
            ret += tree[ri].end() - upper_bound(all(tree[ri]), val);
            --ri;
        }
    }
    return ret;
}




signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;
    vector<int> zip(n);
    vector<pi> a(n);
    for (int i = 0; i < n; i++) {
        auto &[x, y] = a[i];
        cin >> x >> y;
        zip[i] = x;
    }

    sort(all(zip));
    zip.erase(unique(all(zip)), zip.end());

    sz = sz(zip);

    for (auto &[x, y] : a) {
        x = lower_bound(all(zip), x) - zip.begin();
        tree[x + sz].push_back(y);
    }

    for (int i = sz; i < 2 * sz; i++) {
        sort(all(tree[i]));
    }

    for (int i = sz - 1; i >= 1; i--) {
        tree[i].resize(sz(tree[i << 1]) + sz(tree[i << 1 | 1]));
        merge(all(tree[i << 1]), all(tree[i << 1 | 1]), tree[i].begin());
    }

    ll res = 0;

    for (auto [x, y] : a) {

        // 0 ~ x-1, x+1 ~ sz-1

        res += ll(solve(0, x - 1, y)) * solve(x + 1, sz - 1, y);

    }

    cout << res % (int(1e9) + 7) << '\n';







    return 0;
}
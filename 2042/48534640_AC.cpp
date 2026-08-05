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
    vector<int> arr(n + 1), tree(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
        tree[i] = arr[i];
    }

    for (int i = 1; i <= n; i++) {
        int j = i + (i & -i);
        if (j <= n) {
            tree[j] += tree[i];
        }
    }

    auto solve = [&](int idx)->int {
        int ret = 0;
        while (idx > 0) {
            ret += tree[idx];
            idx -= idx & -idx;
        }
        return ret;
    };

    auto update = [&](int idx, int val)->void {
        while (idx <= n) {
            tree[idx] += val;
            idx += idx & -idx;
        }
    };


    m += k;
    while (m--) {   
        int a, b, c; cin >> a >> b >> c;

        if (a == 1) {
            update(b, c - arr[b]);
            arr[b] = c;
        }
        else {
            cout << solve(c) - solve(b - 1) << '\n';
        }
    }






    return 0;
}


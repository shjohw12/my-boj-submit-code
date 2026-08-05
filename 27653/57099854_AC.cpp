#include <bits/stdc++.h>
using namespace std;

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);

    int n;
    cin >> n;
    vector<int> weights(n);
    for (auto &x : weights) {
        cin >> x;
    }

    long long res = accumulate(weights.begin(), weights.end(), 0LL);

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;

        --u, --v;

        res -= min(weights[u], weights[v]);
    }

    cout << res << '\n';

    return 0;
}
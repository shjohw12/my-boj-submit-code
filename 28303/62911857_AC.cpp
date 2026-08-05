#include<bits/stdc++.h>

using namespace std;

int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, K;
    cin >> n >> K;

    vector<int> arr(n);
    for (auto &x: arr) {
        cin >> x;
    }

    multiset<int> se;
    for (int i = 0; i < n; i++) {
        se.insert(arr[i] + i * K);
    }

    int res = -2e9;

    for (int i = 0; i < n - 1; i++) {
        se.erase(se.find(arr[i] + i * K));
        res = max(res, arr[i] + i * K - (*se.begin()));
    }

    reverse((arr).begin(), (arr).end());

    se.clear();

    for (int i = 0; i < n; i++) {
        se.insert(arr[i] + i * K);
    }

    for (int i = 0; i < n - 1; i++) {
        se.erase(se.find(arr[i] + i * K));
        res = max(res, arr[i] + i * K - (*se.begin()));
    }

    cout << res << '\n';

    return 0;
}
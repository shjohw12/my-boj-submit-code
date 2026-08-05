#include <bits/stdc++.h>

#define int ll
using namespace std;
using ll = long long;

signed main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N, K;
    cin >> N >> K;

    vector<int> ord(N);

    for (int i = 0; i < N; i++) {
        int a, b;
        cin >> a >> b;
        ord[i] = b - a;
    }

    sort((ord).begin(), (ord).end());

    cout << max(0LL, ord[K - 1]) << '\n';

    return 0;
}
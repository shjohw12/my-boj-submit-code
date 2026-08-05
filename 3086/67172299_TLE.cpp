#include <bits/stdc++.h>
using namespace std;

int dp[1010][1010];

int solve(int n, int m) {
    if (n == 0 || m == 0) {
        return 0;
    }
    if (n > m) {
        swap(n, m);
    }
    if (n == m) {
        return 1;
    }
    int &ret = dp[n][m];
    if (ret != 0) {
        return ret;
    }

    ret = (int)1e9;

    for (int i = 1; i + i <= n; i++) {
        ret = min(ret, solve(i, m) + solve(n - i, m));
    }
    for (int i = 1; i + i <= m; i++) {
        ret = min(ret, solve(n, i) + solve(n, m - i));
    }

    return ret;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N, M;
    cin >> N >> M;

    cout << solve(N, M) << '\n';

    return 0;
}
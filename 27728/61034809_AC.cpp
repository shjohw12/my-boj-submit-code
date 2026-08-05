#include <bits/stdc++.h>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

#ifdef LOCAL
    freopen("output.txt", "w", stdout);
#endif

    int n;
    cin >> n;

    int q;
    cin >> q;

    vector<vector<int>> grid(n, vector<int>(n));
    for (auto &row: grid) {
        for (auto &col: row) {
            cin >> col;
        }
    }

    auto sfs = grid;
    for (auto &row: sfs) {
        for (int i = n - 2; i >= 0; i--) {
            row[i] += row[i + 1];
        }
    }

    auto dp = sfs;
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < n; j++) {
            dp[i][j] = min(dp[i][j], dp[i - 1][j]);
        }
    }

    while (q--) {
        int r;
        int c;
        cin >> r >> c;
        --r;
        --c;

        int L;
        cin >> L;

        int res = sfs[r][c];

        // j에서 점프
        int cur = 0;
        for (int j = c; j < n; j++) {
            res = min(res, cur + dp[r - L][j]);
            cur += grid[r][j];
        }

        cout << res << '\n';
    }


    return 0;
}
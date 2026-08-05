#include<bits/stdc++.h>

using namespace std;

int dp[1001001];

int solve(int n) {
    if (n == 1) return 1;
    if (n == 2) return 2;
    if (dp[n] != -1) {
        return dp[n];
    }
    return dp[n] = (solve(n - 1) + solve(n - 2)) % 15746;
}

void Main(int testCase) {
    memset(dp, -1, sizeof(dp));

    int n;
    cin >> n;
    cout << solve(n) << '\n';
}

int main() {
#ifdef LOCAL
    freopen("01.in", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int TestCase = 1;
//    cin >> TestCase;
    for (int testCase = 0; testCase < TestCase; testCase++) {
        Main(testCase);
    }

    return 0;
}
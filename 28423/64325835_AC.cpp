#include<bits/stdc++.h>

using namespace std;


array<int, 100100> dp;

int solve(long long x) {
    if (x > 100'000) {
        return -1;
    }

    if (dp[x] != -3 && dp[x] != -2) {
        return dp[x];
    }

    if (dp[x] == -2) {
        return dp[x] = 0;
    }

    dp[x] = -2;

    string s = to_string(x);
    long long sum = 0;
    long long gop = 1;
    for (auto ch: s) {
        sum += ch - '0';
        gop *= ch - '0';
    }
    long long nxt = stoll(to_string(sum) + to_string(gop));
    if (x == nxt) {
        return dp[x] = 1;
    }
    return dp[x] = solve(nxt);
}

void Main(int testCase) {
    int L, R;
    cin >> L >> R;

    fill((dp).begin(), (dp).end(), -3);

    for (int i = 100'000; i >= 1; i--) {
        solve(i);
    }

    int res = 0;
    for (int i = L; i <= R; i++) {
        res += dp[i];
    }

    cout << res << '\n';
}

int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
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
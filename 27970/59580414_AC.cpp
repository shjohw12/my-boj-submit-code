#include <bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(), (x).end()
using namespace std;
using ll = long long;
constexpr int INF = 0x3f3f3f3f3f3f3f3f;
constexpr int MINF = 0xc0c0c0c0c0c0c0c0;

constexpr int MOD = int(1e9) + 7;

void Main(int testCase) {
    string s;
    cin >> s;

    int res = 0;

    for (int i = 0, j = 1; i < sz(s); i++, j = j * 2 % MOD) {
        if (s[i] == 'O') {
            res += j;
            res %= MOD;
        }
    }

    cout << res << '\n';
}

signed main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);

    int TestCase = 1;
    for (int testCase = 0; testCase < TestCase; testCase++) {
        Main(testCase);
    }

    return 0;
}
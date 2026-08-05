#include <bits/stdc++.h>
#define int ll
using namespace std;
using ll = long long;
constexpr int INF = 0x3f3f3f3f3f3f3f3f;
constexpr int MINF = 0xc0c0c0c0c0c0c0c0;

void Main(int testCase) {
    int n, m;
    cin >> n >> m;
    vector<int> dp(m);
    // dp[i] = 이전 회차에서 무기 i를 사용하였을 때 클리어 시간의 최솟값
    for (auto &x : dp) {
        cin >> x;
    }

    vector<int> weapon(m);
    vector<int> premin(m);
    vector<int> sufmin(m);

    for (int i = 1; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> weapon[j];
            premin[j] = sufmin[j] = dp[j];
        }
        for (int j = 1; j < m; j++) {
            premin[j] = min(premin[j - 1], dp[j]);
        }
        for (int j = m - 2; j >= 0; j--) {
            sufmin[j] = min(sufmin[j + 1], dp[j]);
        }
        for (int j = 0; j < m; j++) {
            dp[j] = min(j == 0 ? INF : premin[j - 1],
                        j == m - 1 ? INF : sufmin[j + 1]) +
                    weapon[j];
        }
    }

    cout << *min_element((dp).begin(), (dp).end()) << '\n';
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
    // cin >> TestCase;

    for (int testCase = 0; testCase < TestCase; testCase++) {
        Main(testCase);
    }

    return 0;
}
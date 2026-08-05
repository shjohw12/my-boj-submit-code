#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



int A[105][105];
__int128 dp[105][105];



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n; cin >> n;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> A[i][j];
        }
    }
    dp[1][1] = 1;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int k = A[i][j];
            if (k > 0) {
                if (j + k <= n) {
                    dp[i][j + k] += dp[i][j];
                }
                if (i + k <= n) {
                    dp[i + k][j] += dp[i][j];
                }
            }
        }
    }

    __int128 ans = dp[n][n];

    if (ans == 0) {
        cout << 0 << '\n';
        return 0;
    }

    vector<int> res;
    while (ans > 0) {
        res.push_back(ans % 10);
        ans /= 10;
    }

    reverse(all(res));
    for (auto i : res) {
        cout << i;
    }
    cout << '\n';



    return 0;
}
#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


int dp[80][10];


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int TC; cin >> TC;
    while (TC--) {
        string s; cin >> s;
        bool ok = 1;

        int n = sz(s);

        for (int i = 1; i < n; i++) {
            if (s[i] < s[i - 1]) {
                ok = 0;
                break;
            }
        }
        if (ok == 0) {
            cout << -1 << '\n';
            continue;
        }

        vector<vector<int>> dp(n, vector<int>(10));
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = s[i] - '0';
        }

        for (int i = 0; i <= a[0]; i++) {
            dp[0][i] = 1;
        }

        for (int i = 1; i < n; i++) {
            for (int j = 0; j < 10; j++) {
                for (int k = j; k < 10; k++) {
                    dp[i][k] += dp[i - 1][j] - (j == a[i - 1] && k > a[i]);
                }
            }
        }

        int res = 0;
        for (int j = 0; j < 10; j++) {
            res += dp[n - 1][j];
        }
        --res;

        cout << res << '\n';



    }






    return 0;
}
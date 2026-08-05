#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

pii dp[1010][1010];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    for (int i=0; i<1010; i++) {
        for (int j=0; j<1010; j++) {
            if (i > j) dp[i][j].fi = 0;
        }
    }
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int n; cin>>n;
        int A[1010];
        for (int i=1; i<=n; i++) {
            cin>>A[i];
            dp[i][i] = {A[i], 0};
        }
        for (int i=2; i<=n; i++) {
            for (int j=1; j<=n-i+1; j++) {
                int le = dp[j+1][j+i-1].se ? dp[j+1][j+i-2].fi : dp[j+2][j+i-1].fi;
                int ri = dp[j][j+i-2].se ? dp[j][j+i-3].fi : dp[j+1][j+i-2].fi;
                if (le + A[j] > ri + A[j+i-1]) {
                    dp[j][j+i-1] = {A[j] + le, 0};
                }
                else {
                    dp[j][j+i-1] = {A[j+i-1] + ri, 1};
                }
            }
        }
        cout << dp[1][n].fi << '\n';
    }
    return 0;
}
#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    char A[105], B[105];
    string dp[105][105];
    while (1) {
        cin>>(A+1)>>(B+1);
        if (cin.eof()) break;
        int n = strlen(A+1), m = strlen(B+1);
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=m; j++) dp[i][j].clear();
        }
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=m; j++) {
                if (A[i] == B[j]) {
                    dp[i][j] = dp[i-1][j-1];
                    dp[i][j].pb(A[i]);
                }
                else {
                    if (zmrl(dp[i-1][j]) > zmrl(dp[i][j-1])) {
                        dp[i][j] = dp[i-1][j];
                    }
                    else {
                        dp[i][j] = dp[i][j-1];
                    }
                }
            }
        }
        int sz = zmrl(dp[n][m]);
        string S[105];
        int aprv = 0, bprv = 0;
        for (int i=0; i<sz; i++) {
            int acur = aprv, bcur = bprv;
            while (1) {
                ++acur;
                if (A[acur] == dp[n][m][i]) {
                    for (int j=aprv+1; j<=acur-1; j++) {
                        S[i].pb(A[j]);
                    }
                    aprv = acur;
                    break;
                }
            }
            while (1) {
                ++bcur;
                if (B[bcur] == dp[n][m][i]) {
                    for (int j=bprv+1; j<=bcur-1; j++) {
                        S[i].pb(B[j]);
                    }
                    bprv = bcur;
                    break;
                }
            }
        }
        for (int j=aprv+1; j<=n; j++) {
            S[sz].pb(A[j]);
        }
        for (int j=bprv+1; j<=m; j++) {
            S[sz].pb(B[j]);
        }
        string res;
        for (int i=0; i<sz; i++) {
            res += S[i];
            res.pb(dp[n][m][i]);
        }
        res += S[sz];
        cout<<res<<'\n';
    }
    return 0;
}
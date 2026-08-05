#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

unsigned char dp[202][202][22];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,x; cin>>n>>x;
    memset(dp, 0xff, sizeof(dp));

    for (int i=1; i<=n; i++) {
        for (int k=1; k<=x; k++) dp[i][i][k] = 1;
        int a; cin>>a;
        dp[i][i][a] = 0;
    }

    for (int iter=1; iter<n; iter++) {


        for (int i=1; i<=n-iter; i++) {


            unsigned char mmin = 0xff;

            for (int j=i; j<i+iter; j++) {

                for (int k=1; k<=x; k++) {
                    unsigned char cur = dp[i][j][k]+dp[j+1][i+iter][k];
                    if (dp[i][i+iter][k] > cur) dp[i][i+iter][k] = dp[i][j][k]+dp[j+1][i+iter][k];
                    mmin = min(mmin, cur);
                }

            }

            for (int k=1; k<=x; k++) {
                if (dp[i][i+iter][k] > mmin+1) dp[i][i+iter][k] = mmin+1;
            }


        }

    }

    unsigned char res = 0xff;

    for (int i=1; i<=x; i++) res = min(res, dp[1][n][i]);

    cout << (int)(res) << '\n';


    return 0;
}
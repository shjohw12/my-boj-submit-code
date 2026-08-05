#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

double cald(pii P, pii Q) {
    return sqrt((P.fi-Q.fi)*(P.fi-Q.fi) + (P.se-Q.se)*(P.se-Q.se));
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    pii A[520];
    double dp[520][520];
    for (int tc=1; tc<=TC; tc++) {
        int n; cin>>n;
        for (int i=1; i<=n; i++) cin>>A[i].fi>>A[i].se;
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=n; j++) dp[i][j] = 1e18;
        }
        dp[2][1] = cald(A[1],A[2]);
        for (int i=2; i<n; i++) {
            for (int j=1; j<i; j++) {
                dp[i+1][j] = min(dp[i+1][j], dp[i][j]+cald(A[i],A[i+1]));
                dp[i+1][i] = min(dp[i+1][i], dp[i][j]+cald(A[j],A[i+1]));
            }
        }
        double res = dp[n][1]+cald(A[1],A[n]);
        for (int i=2; i<n; i++) res = min(res, dp[n][i]+cald(A[i],A[n]));
        cout<<res<<'\n';
    }
    return 0;
}
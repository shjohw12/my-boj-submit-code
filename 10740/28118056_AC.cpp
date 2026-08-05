#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[3][150150];
int dp[150150][8][3];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int tt=0; tt<3; tt++) {
        for (int i=1; i<=n; i++) cin>>A[tt][i];
    }

    memset(dp, 0x3f, sizeof dp);

    dp[1][1<<0][0] = A[0][1];
    dp[1][1<<1][1] = A[1][1];
    dp[1][1<<2][2] = A[2][1];

    for (int i=2; i<=n; i++) {
        for (int msk=1; msk<8; msk++) {
            for (int k=0; k<3; k++) {
                if (msk & (1<<k)) {
                    // 1. k 원래 있었음
                    dp[i][msk][k] = min(dp[i][msk][k], dp[i-1][msk][k] + A[k][i]);
                    // 2. k 원래 없었음
                    for (int kk=0; kk<3; kk++) {
                        if (kk != k && msk & (1<<kk)) {
                            dp[i][msk][k] = min(dp[i][msk][k], dp[i-1][msk^(1<<k)][kk] + A[k][i]);
                        }
                    }
                }
            }
        }
    }

    cout<<min({dp[n][7][0], dp[n][7][1], dp[n][7][2]})<<'\n';

    return 0;
}
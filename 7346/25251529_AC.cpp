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
const int minf = 0xc0c0c0c0c0c0c0c0;
const int score[][5] = {
    {5,-1,-2,-1,-3},
    {-1,5,-3,-2,-4},
    {-2,-3,5,-2,-2},
    {-1,-2,-2,5,-1},
    {-3,-4,-2,-1,inf}
};

int dp[105][105];

int c2i(char c) {
    if (c=='A') return 0;
    if (c=='C') return 1;
    if (c=='G') return 2;
    return 3;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    char A[105], B[105];
    for (int tc=1; tc<=TC; tc++) {
        int n,m; cin>>n>>(A+1)>>m>>(B+1);
        for (int i=1; i<=n; i++) {
            dp[i][0] = dp[i-1][0] + score[c2i(A[i])][4];
        }
        for (int j=1; j<=m; j++) {
            dp[0][j] = dp[0][j-1] + score[c2i(B[j])][4];
        }
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=m; j++) {
                int x = c2i(A[i]), y = c2i(B[j]);
                dp[i][j] = dp[i-1][j-1] + score[x][y];
                dp[i][j] = max(dp[i][j], max(dp[i][j-1]+score[y][4], dp[i-1][j]+score[x][4]));
            }
        }
        cout<<dp[n][m]<<'\n';
    }
    return 0;
}
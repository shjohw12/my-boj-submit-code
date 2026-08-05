#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


int dp[2][405][405][3];


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; string s; cin>>n>>s;
    vector<int> A(n+5);
    vector<vector<int>> Cnt(n+5, vector<int>(3));
    vector<vector<int>> inv(3, vector<int>(n+5));

    for (int i=1; i<=n; i++) {
        if (s[i-1] == 'R') A[i] = 0;
        else if (s[i-1] == 'G') A[i] = 1;
        else A[i] = 2;
        for (int j=0; j<3; j++) {
            Cnt[i][j] = Cnt[i-1][j];
        }
        ++Cnt[i][A[i]];
        inv[A[i]][Cnt[i][A[i]]] = i;
    }

    memset(dp[0], 0x3f, sizeof(dp[0]));
    dp[0][0][0][0] = dp[0][0][0][1] = dp[0][0][0][2] = 0;

    for (int i=0; i<n; i++) {
        memset(dp[~i&1], 0x3f, sizeof(dp[0]));

        for (int j=0; j<=i && Cnt[n][0] >= j; j++) {
            for (int k=max(0,i-j-Cnt[n][2]); k<=i-j && Cnt[n][1] >= k; k++) {

                for (int l=0; l<3; l++) {
                    if (dp[i&1][j][k][l] == inf) continue;
                    for (int m=0; m<3; m++) {
                        if (l == m) continue;

                        if (m == 0) {
                            // 0 이 j+1개
                            if (inv[0][j+1] == 0) continue;

                            int x = inv[0][j+1];

                            dp[~i&1][j+1][k][m] = min(dp[~i&1][j+1][k][m], dp[i&1][j][k][l] +
                            max(0, k - Cnt[x][1]) + max(0, i-j-k - Cnt[x][2]));
                            // printf("%lld\n", dp_nxt[j+1][k][m]);
                        }
                        else if (m == 1) {
                            // 1 이 k+1개
                            if (inv[1][k+1] == 0) continue;

                            int x = inv[1][k+1];

                            dp[~i&1][j][k+1][m] = min(dp[~i&1][j][k+1][m], dp[i&1][j][k][l] +
                            max(0, j - Cnt[x][0]) + max(0, i-j-k - Cnt[x][2]));
                            // printf("%lld\n", dp_nxt[j][k+1][m]);
                        }
                        else {
                            // 2 가 i+1-j-k개
                            if (inv[2][i+1-j-k] == 0) continue;

                            int x = inv[2][i+1-j-k];

                            dp[~i&1][j][k][m] = min(dp[~i&1][j][k][m], dp[i&1][j][k][l] +
                            max(0, j - Cnt[x][0]) + max(0, k - Cnt[x][1]));
                            // printf("%lld\n", dp_nxt[j][k][m]);
                        }
                    }
                }
            }
        }
    }

    int res = min({dp[n&1][Cnt[n][0]][Cnt[n][1]][0], dp[n&1][Cnt[n][0]][Cnt[n][1]][1], dp[n&1][Cnt[n][0]][Cnt[n][1]][2]});

    if (res == inf) res = -1;

    cout<<res<<'\n';

    return 0;
}
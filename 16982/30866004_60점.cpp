#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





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

    vector<vector<vector<unsigned short>>> dp(1, vector<vector<unsigned short>>(1, vector<unsigned short>(3, -1)));
    dp[0][0][0] = dp[0][0][1] = dp[0][0][2] = 0;

    for (int i=0; i<n; i++) {
        vector<vector<vector<unsigned short>>> dp_nxt(i+2, vector<vector<unsigned short>>(i+2, vector<unsigned short>(3, -1)));

        for (int j=0; j<=i && Cnt[n][0] >= j; j++) {
            for (int k=max(0,i-j-Cnt[n][2]); k<=i-j && Cnt[n][1] >= k; k++) {

                for (int l=0; l<3; l++) {
                    if (dp[j][k][l] == -1) continue;
                    for (int m=0; m<3; m++) {
                        if (l == m) continue;

                        if (m == 0) {
                            // 0 이 j+1개
                            if (inv[0][j+1] == 0) continue;

                            int x = inv[0][j+1];

                            if (dp_nxt[j+1][k][m] > dp[j][k][l] + max(0, k - Cnt[x][1]) + max(0, i-j-k - Cnt[x][2])) {
                                dp_nxt[j+1][k][m] = dp[j][k][l] + max(0, k - Cnt[x][1]) + max(0, i-j-k - Cnt[x][2]);
                            }
                            // printf("%lld\n", dp_nxt[j+1][k][m]);
                        }
                        else if (m == 1) {
                            // 1 이 k+1개
                            if (inv[1][k+1] == 0) continue;

                            int x = inv[1][k+1];

                            if (dp_nxt[j][k+1][m] > dp[j][k][l] + max(0, j - Cnt[x][0]) + max(0, i-j-k - Cnt[x][2])) {
                                dp_nxt[j][k+1][m] = dp[j][k][l] + max(0, j - Cnt[x][0]) + max(0, i-j-k - Cnt[x][2]);
                            }
                            // printf("%lld\n", dp_nxt[j][k+1][m]);
                        }
                        else {
                            // 2 가 i+1-j-k개
                            if (inv[2][i+1-j-k] == 0) continue;

                            int x = inv[2][i+1-j-k];

                            if (dp_nxt[j][k][m] > dp[j][k][l] + max(0, j - Cnt[x][0]) + max(0, k - Cnt[x][1])) {
                                dp_nxt[j][k][m] = dp[j][k][l] + max(0, j - Cnt[x][0]) + max(0, k - Cnt[x][1]);
                            }
                            // printf("%lld\n", dp_nxt[j][k][m]);
                        }
                    }
                }
            }
        }

        swap(dp,dp_nxt);
    }

    unsigned short res = min({dp[Cnt[n][0]][Cnt[n][1]][0], dp[Cnt[n][0]][Cnt[n][1]][1], dp[Cnt[n][0]][Cnt[n][1]][2]});

    cout<<short(res)<<'\n';

    return 0;
}
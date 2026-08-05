#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



int D[505];
int Z[505];
bool B[505];
// [갈때][올때]
int dp[505][505];



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n; cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> D[i] >> Z[i] >> B[i];
    }


    dp[1][1] = 1;

    for (int i = 2; i <= n; i++) {
        if (Z[1] >= D[i]) {
            dp[i][1] += 1;
        }
    }


    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i == j) {
                continue;
            }

            if (i < j) {
                for (int k = i + 1; k <= n; k++) {
                    if (j != n && k == j) {
                        continue;
                    }

                    if (Z[i] >= D[k] - D[i]) {
                        dp[k][j] += dp[i][j];
                        if (dp[k][j] >= 1000) {
                            dp[k][j] -= 1000;
                        }
                    }
                }
            }
            else {
                for (int k = j + 1; k <= n; k++) {
                    if (i != n && k == i) {
                        continue;
                    }

                    if (Z[k] >= D[k] - D[j] && B[k]) {
                        dp[i][k] += dp[i][j];
                        if (dp[i][k] >= 1000) {
                            dp[i][k] -= 1000;
                        }
                    }


                }
            }


        }
    }


    cout << dp[n][n] << '\n';


    return 0;
}
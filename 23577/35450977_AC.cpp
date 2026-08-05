#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



bool hi[10][10][10][10];
int dp[11][11][11][11][11][11][11][11];


int res = 0;

pi P[4];
pi Q[4];


void dfs(int idx) {
    if (idx == 4) {
        res += dp[Q[0].first][Q[0].second][Q[1].first][Q[1].second][Q[2].first][Q[2].second][Q[3].first][Q[3].second];
        return;
    }

    if (P[idx].first == P[idx].second) {
        Q[idx].first = Q[idx].second = P[idx].first;
        dfs(idx + 1);
    }
    else {
        int s = P[idx].first, e = P[idx].second;
        if (s > e) {
            swap(s, e);
        }

        Q[idx].first = 1, Q[idx].second = s - 1;
        dfs(idx + 1);
        Q[idx].first = s + 1, Q[idx].second = e - 1;
        dfs(idx + 1);
        Q[idx].first = e + 1, Q[idx].second = 9;
        dfs(idx + 1);
    }

}




signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);


    int n; cin >> n;
    vector<array<int, 4>> A(n);
    for (int i = 0; i < n; i++) {
        string s; cin >> s;
        int a = s[0] - '0', b = s[1] - '0', c = s[2] - '0', d = s[3] - '0';
        A[i] = { a,b,c,d };
        hi[a][b][c][d] = true;
    }

    for (int a1 = 1; a1 <= 9; a1++) {
        for (int a2 = a1; a2 <= 9; a2++) {

            for (int b1 = 1; b1 <= 9; b1++) {
                for (int b2 = b1; b2 <= 9; b2++) {

                    for (int c1 = 1; c1 <= 9; c1++) {
                        for (int c2 = c1; c2 <= 9; c2++) {

                            for (int d1 = 1; d1 <= 9; d1++) {
                                for (int d2 = d1; d2 <= 9; d2++) {

                                    int &ref = dp[a1][a2][b1][b2][c1][c2][d1][d2];

                                    ref += dp[a1][a2 - 1][b1][b2][c1][c2][d1][d2];
                                    ref += dp[a1][a2][b1][b2 - 1][c1][c2][d1][d2];
                                    ref += dp[a1][a2][b1][b2][c1][c2 - 1][d1][d2];
                                    ref += dp[a1][a2][b1][b2][c1][c2][d1][d2 - 1];

                                    ref -= dp[a1][a2 - 1][b1][b2 - 1][c1][c2][d1][d2];
                                    ref -= dp[a1][a2 - 1][b1][b2][c1][c2 - 1][d1][d2];
                                    ref -= dp[a1][a2 - 1][b1][b2][c1][c2][d1][d2 - 1];
                                    ref -= dp[a1][a2][b1][b2 - 1][c1][c2 - 1][d1][d2];
                                    ref -= dp[a1][a2][b1][b2 - 1][c1][c2][d1][d2 - 1];
                                    ref -= dp[a1][a2][b1][b2][c1][c2 - 1][d1][d2 - 1];

                                    ref += dp[a1][a2][b1][b2 - 1][c1][c2 - 1][d1][d2 - 1];
                                    ref += dp[a1][a2 - 1][b1][b2][c1][c2 - 1][d1][d2 - 1];
                                    ref += dp[a1][a2 - 1][b1][b2 - 1][c1][c2][d1][d2 - 1];
                                    ref += dp[a1][a2 - 1][b1][b2 - 1][c1][c2 - 1][d1][d2];


                                    ref -= dp[a1][a2 - 1][b1][b2 - 1][c1][c2 - 1][d1][d2 - 1];

                                    ref += hi[a2][b2][c2][d2];
                                }
                            }

                        }
                    }


                }
            }


        }
    }



    assert(dp[1][9][1][9][1][9][1][9] == n);




    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            for (int k = 0; k < 4; k++) {
                P[k].first = A[i][k];
                P[k].second = A[j][k];
            }
            dfs(0);
        }
    }



    cout << res / 3 << '\n';


    return 0;
}
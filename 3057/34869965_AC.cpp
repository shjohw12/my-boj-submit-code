#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int mod = int(1e9) + 7;

int POW(int a, int b) {
    int ret = 1;
    for (; b; b >>= 1, a = ll(a) * a % mod) {
        if (b & 1) {
            ret = ll(ret) * a % mod;
        }
    }
    return ret;
}

void add(int &a, int b) {
    a += b;
    if (a >= mod) {
        a -= mod;
    }
    if (a < 0) {
        a += mod;
    }
}


char A[305][305];

int up[305][305];
int down[305][305];
int le[305][305];
int ri[305][305];

int up_nxt[305][305];
int down_nxt[305][305];
int le_nxt[305][305];
int ri_nxt[305][305];


bool dp[305][305][305];



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n, m; cin >> n >> m;

    for (int i = 1; i <= n; i++) {
        cin >> (A[i] + 1);
    }


    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            up[i][j] = down[i][j] = le[i][j] = ri[i][j] = A[i][j];
        }
    }


    int res = -1;


    memset(dp[0], -1, sizeof(dp[0]));
    memset(dp[1], -1, sizeof(dp[1]));

    for (int k = 2; k <= min(n, m); k++) {

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                // up
                if (i >= k) {
                    up_nxt[i][j] = up[i - 1][j] + ll(A[i][j]) * POW(127, k - 1) % mod;
                    if (up_nxt[i][j] >= mod) {
                        up_nxt[i][j] -= mod;
                    }
                }

                // down
                if (i + k - 1 <= n) {
                    down_nxt[i][j] = down[i + 1][j] + ll(A[i][j]) * POW(127, k - 1) % mod;
                    if (down_nxt[i][j] >= mod) {
                        down_nxt[i][j] -= mod;
                    }
                }

                // left
                if (j >= k) {
                    le_nxt[i][j] = le[i][j - 1] + ll(A[i][j]) * POW(127, k - 1) % mod;
                    if (le_nxt[i][j] >= mod) {
                        le_nxt[i][j] -= mod;
                    }
                }

                // right
                if (j + k - 1 <= m) {
                    ri_nxt[i][j] = ri[i][j + 1] + ll(A[i][j]) * POW(127, k - 1) % mod;
                    if (ri_nxt[i][j] >= mod) {
                        ri_nxt[i][j] -= mod;
                    }
                }
            }
        }


        memcpy(up, up_nxt, sizeof(up));
        memcpy(down, down_nxt, sizeof(down));
        memcpy(le, le_nxt, sizeof(le));
        memcpy(ri, ri_nxt, sizeof(ri));

        for (int i = 1; i <= n; i++) {
            if (i + k - 1 > n) {
                break;
            }
            for (int j = 1; j <= m; j++) {
                if (j + k - 1 > m) {
                    break;
                }
                if (dp[k - 2][i + 1][j + 1] == false) {
                    continue;
                }

                if (down[i][j] == up[i + k - 1][j + k - 1] && ri[i][j] == le[i + k - 1][j + k - 1]) {
                    dp[k][i][j] = true;
                    res = k;
                }
            }
        }
    }




    cout << res << '\n';


    return 0;
}
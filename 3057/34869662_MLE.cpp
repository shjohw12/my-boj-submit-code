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

int up[305][305][305];
int down[305][305][305];
int Left[305][305][305];
int Right[305][305][305];

bool dp[305][305][305];



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n, m; cin >> n >> m;

    for (int i = 1; i <= n; i++) {
        cin >> (A[i] + 1);
    }


    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            up[1][i][j] = down[1][i][j] = Left[1][i][j] = Right[1][i][j] = A[i][j];
        }
    }

    for (int k = 2; k <= min(n, m); k++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                // up
                if (i >= k) {
                    add(up[k][i][j], up[k - 1][i - 1][j] + ll(A[i][j]) * POW(127, k - 1) % mod);
                }

                // down
                if (i + k - 1 <= n) {
                    add(down[k][i][j], down[k - 1][i + 1][j] + ll(A[i][j]) * POW(127, k - 1) % mod);
                }

                // left
                if (j >= k) {
                    add(Left[k][i][j], Left[k - 1][i][j - 1] + ll(A[i][j]) * POW(127, k - 1) % mod);
                }

                // right
                if (j + k - 1 <= m) {
                    add(Right[k][i][j], Right[k - 1][i][j + 1] + ll(A[i][j]) * POW(127, k - 1) % mod);
                }
            }
        }
    }

    memset(dp[0], -1, sizeof(dp[0]));
    memset(dp[1], -1, sizeof(dp[1]));

    int res = -1;

    for (int k = 2; k <= min(n, m); k++) {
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
                if (down[k][i][j] == up[k][i + k - 1][j + k - 1] && Right[k][i][j] == Left[k][i + k - 1][j + k - 1]) {
                    dp[k][i][j] = true;
                    res = k;
                }
            }
        }
    }



    cout << res << '\n';


    return 0;
}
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

int R,C;
char A[105][105];
int dp[105][105][105];

signed main() {
    // ios::sync_with_stdio(0); cin.tie(0);

    cin>>R>>C;
    for (int i=1; i<=R; i++) cin>>(A[i]+1);
    for (int i=1; i<=R; i++) {
        for (int j=1; j<=C; j++) {
            if (A[i][j] == 'x') {
                dp[1][i][j] = 1;
            }
        }
    }

    for (int k=2; k<=min(R,C); k++) {
        for (int i=1; i+k-1<=R; i++) {
            for (int j=1; j+k-1<=C; j++) {
                if (A[i][j] != 'x' || !dp[k-1][i+1][j+1]) continue;

                bool yes = 1;
                for (int jj=j; jj<=j+k-1; jj++) {
                    if (A[i][jj] != 'x') {
                        yes = 0;
                        break;
                    }
                }
                for (int ii=i; ii<=i+k-1; ii++) {
                    if (A[ii][j] != 'x') {
                        yes = 0;
                        break;
                    }
                }
                if (yes) {
                    dp[k][i][j] = 1;
                }
            }
        }
    }
    using ti = tuple<int,int,int>;
    ti x = ti(0,0,0), y;

    for (int i=1; i<=R; i++) {
        for (int j=1; j<=C; j++) {
            for (int k=min(R-i+1, C-j+1); k; k--) {
                if (dp[k][i][j]) {
                    if (get<0>(x) == 0) {
                        x = ti(i, j, k);
                        y = ti(i, j, 1);
                    }
                    else {
                        if (k >= get<2>(y)) {
                            y = ti(i, j, k);
                        }
                    }
                    break;
                }
            }
        }
    }
    auto [x1,x2,x3] = x;
    auto [y1,y2,y3] = y;
    printf("%lld %lld %lld\n%lld %lld %lld\n", x1,x2,x3,y1,y2,y3);

    return 0;
}
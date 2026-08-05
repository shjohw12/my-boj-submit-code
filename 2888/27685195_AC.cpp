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

char A[1010][1010];
int ri[1010][1010];
int dp1[1010][1010][4];
int dp2[1010][1010][5];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int R,C; cin>>R>>C;
    for (int i=1; i<=R; i++) cin>>(A[i]+1);

    const char cc[] = {'M', 'S'};

    for (int tt=0; tt<2; tt++) {

        memset(ri, 0, sizeof(ri));
        memset(dp1, 0, sizeof(dp1));
        memset(dp2, 0, sizeof(dp2));

        for (int i=1; i<=R; i++) {
            for (int j=C; j; j--) {
                ri[i][j] = ri[i][j+1] + (A[i][j] == cc[tt]);
            }
        }


        for (int i=1; i<=R; i++) {
            for (int j=1; j<=C; j++) {
                dp1[i][j][0] = dp1[i-1][j][0] + (A[i][j] == cc[tt]);
                dp1[i][j][1] = dp1[i][j-1][1] + (A[i][j] == cc[tt]);
                dp1[i][j][2] = dp1[i-1][j-1][2] + dp1[i-1][j][0] + dp1[i][j-1][1] + (A[i][j] == cc[tt]);
                dp1[i][j][3] = dp1[i-1][j+1][3] + dp1[i-1][j][0] + ri[i][j+1] + (A[i][j] == cc[tt]);
            }
        }

        int res = 0;

        for (int i=1; i<=R; i++) {
            for (int j=C; j; j--) {
                dp2[i][j][4] = dp2[i][j+1][4] + ri[i][j+1];
            }
        }

        for (int i=1; i<=R; i++) {
            for (int j=1; j<=C; j++) {
                dp2[i][j][0] = dp2[i-1][j][0] + dp1[i-1][j][0];
                dp2[i][j][1] = dp2[i][j-1][1] + dp1[i][j-1][1];
                dp2[i][j][2] = dp2[i-1][j-1][2] + dp1[i-1][j-1][2] + dp2[i][j][0] + dp2[i][j][1];
                dp2[i][j][3] = dp2[i-1][j+1][3] + dp1[i-1][j+1][3] + dp2[i][j][0] + dp2[i][j][4];
                if (A[i][j] == cc[tt]) {
                    res += dp2[i][j][2] + dp2[i-1][j+1][3] + dp1[i-1][j+1][3];
                }
            }
        }

        cout<<res<<' ';

    }

    cout<<'\n';
    return 0;
}
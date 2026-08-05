#include<bits/stdc++.h>
// #define int ll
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
char A[404][404];
short dp[404][404][404];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    cin>>R>>C;
    for (int i=1; i<=R; i++) cin>>(A[i]+1);

    int res = 0;

    for (int i=1; i<=R; i++) {
        for (int j=1; j<=C; j++) {
            if (A[i][j] != '.') continue;
            dp[i][j][1] = dp[i-1][j][1] + 1;
            res = max(res, 1 + dp[i][j][1]);
            for (int k=j-1; k; k--) {
                if (A[i][k] != '.') break;
                dp[i][j][j-k+1] = dp[i-1][j][j-k+1] + 1;
                res = max(res, j-k+1 + dp[i][j][j-k+1]);
            }
        }
    }

    if (res==0) cout<<0<<'\n';
    else {
        cout<<2*res-1<<'\n';
    }


    return 0;
}
#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[15];
int dp[15][360];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,k; cin>>n>>k;
    for (int i=1; i<=n; i++) cin>>A[i];
    dp[0][0] = 1;
    for (int i=1; i<=n; i++) {
        for (int j=0; j<360; j++) {
            if (dp[i-1][j]) {
                dp[i][j] = 1;
                continue;
            }
            for (int k=0; k<360; k++) {
                if (dp[i-1][k]) {
                    if (abs(j-k)%A[i] == 0) dp[i][j] = 1;
                    if ((j-k+360)%A[i] == 0) dp[i][j] = 1;
                    if ((k-j+360)%A[i] == 0) dp[i][j] = 1;
                }
                if (dp[i][j]) break;
            }
        }
    }
    while (k--) {
        int a; cin>>a;
        cout<<(dp[n][a] ? "YES" : "NO")<<'\n';
    }
    return 0;
}
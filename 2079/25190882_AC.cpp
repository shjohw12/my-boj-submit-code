#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

bool ispal[2020][2020];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    char A[2020]; cin>>(A+1);
    int n = strlen(A+1);
    for (int i=1; i<=n; i++) {
        ispal[i][0] = ispal[i][1] = true;
    }
    for (int j=2; j<=n; j++) {
        for (int i=1; i+j-1<=n; i++) {
            if (A[i] == A[i+j-1] && ispal[i+1][j-2]) {
                ispal[i][j] = true;
            }
        }
    }
    int dp[2020];
    dp[n] = 1; dp[n+1] = 0;
    for (int i=n-1; i>=1; i--) {
        dp[i] = n-i+1;
        for (int j=1; i+j-1<=n; j++) {
            if (ispal[i][j]) {
                dp[i] = min(dp[i], dp[i+j]+1);
            }
        }
    }
    cout<<dp[1]<<'\n';
    return 0;
}
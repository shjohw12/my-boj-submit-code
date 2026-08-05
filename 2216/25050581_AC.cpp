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

int dp[3030][3030];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int a,b,c; cin>>a>>b>>c;
    char A[3030], B[3030]; cin>>(A+1)>>(B+1);
    int n = strlen(A+1), m = strlen(B+1);
    dp[0][0] = 0;
    for (int i=1; i<=n; i++) dp[i][0] = b*i;
    for (int j=1; j<=m; j++) dp[0][j] = b*j;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            dp[i][j] = max(dp[i-1][j-1] + (A[i]==B[j]?a:c), max(dp[i-1][j], dp[i][j-1]) + b);
        }
    }
    cout<<dp[n][m]<<'\n';
    return 0;
}
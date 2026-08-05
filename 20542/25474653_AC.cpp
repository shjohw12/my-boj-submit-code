#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int dp[1001001];
char A[1001001], B[1001001];

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n,m; cin>>n>>m>>(A+1)>>(B+1);
    for (int j=1; j<=m; j++) dp[j] = j;
    for (int i=1; i<=n; i++) {
        int prv = dp[0];
        dp[0] = i;
        for (int j=1; j<=m; j++) {
            int tmp = dp[j];
            int x = (A[i]==B[j]) || (A[i]=='i' && (B[j]=='j'||B[j]=='l')) || (A[i]=='v' && B[j]=='w');
            x = !x;
            dp[j] = min({dp[j-1]+1, dp[j]+1, prv+x});
            prv = tmp;
        }
    }
    cout<<dp[m]<<'\n';
    return 0;
}
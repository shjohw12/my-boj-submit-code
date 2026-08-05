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

char s[1001001];
int dp[1001001][2];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n>>(s+1);
    for (int i=1; i<=n; i++) {
        dp[i][0] = min(dp[i-1][0]+(s[i]=='B'), dp[i-1][1]+1);
        dp[i][1] = min(dp[i-1][1]+(s[i]=='A'), dp[i-1][0]+1);
    }
    cout<<min(dp[n][0], dp[n][1]+1)<<'\n';
    return 0;
}
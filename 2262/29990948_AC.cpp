#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int mn[300][300];
int dp[300][300];


int solve(int le, int ri) {
    if (le == ri) return 0;
    if (~dp[le][ri]) return dp[le][ri];

    int &ret = dp[le][ri]; ret = inf;

    for (int i=le; i<ri; i++) {
        ret = min(ret, solve(le, i) + solve(i+1, ri) + abs(mn[le][i] - mn[i+1][ri]));
    }

    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>mn[i][i];

    for (int i=1; i<=n; i++) {
        for (int j=i+1; j<=n; j++) {
            mn[i][j] = min(mn[i][j-1], mn[j][j]);
        }
    }

    memset(dp, -1, sizeof(dp));

    cout<<solve(1,n)<<'\n';


    return 0;
}
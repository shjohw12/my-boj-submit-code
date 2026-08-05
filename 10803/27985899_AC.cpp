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

int dp[10010][105];

int go(int ga, int se) {
    if (ga == se) return 0;
    if (se > ga) swap(ga, se);
    if (se == 1) return ga-1;
    if (~dp[ga][se]) return dp[ga][se];
    int &ret = dp[ga][se];
    if (ga >= se*3) {
        ret = 1 + go(ga-se, se);
        return ret;
    }
    ret = inf;
    for (int i=1; i<=ga/2; i++) {
        ret = min(ret, go(i, se) + go(ga-i, se) + 1);
    }
    for (int i=1; i<=se/2; i++) {
        ret = min(ret, go(ga, i) + go(ga, se-i) + 1);
    }
    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    memset(dp, -1, sizeof dp);

    int n,m; cin>>n>>m;
    cout<<go(n,m)+1<<'\n';


    return 0;
}
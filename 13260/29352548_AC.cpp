#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

vector<int> zip;
int dp[1010][1010];



int go(int le, int ri) {
    if (le+1 == ri) return 0;
    if (~dp[le][ri]) return dp[le][ri];

    int &ret = dp[le][ri]; ret = inf;
    for (int i=le+1; i<ri; i++) {
        ret = min(ret, go(le, i) + go(i, ri));
    }
    ret += zip[ri] - zip[le];
    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;
    zip.resize(m);
    for (auto &i : zip) cin>>i;
    zip.push_back(0);
    zip.push_back(n);

    sort(all(zip));
    zip.erase(unique(all(zip)), zip.end());
    memset(dp, -1, sizeof dp);

    cout<<go(0,sz(zip)-1)<<'\n';
    return 0;
}
#include<bits/stdc++.h>
#define int long long
#define double long double
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int n,m;
string s,t;
int dp[2020][2020][2];

int dfs(int a, int b, int st) {

    if (dp[a][b][st] != -1) return dp[a][b][st];
    int &ret = dp[a][b][st];
    ret = st==0 ? minf : 0;
    if (a!=n && s[a]!=('0'+st)) ret = max(ret, dfs(a+1, b, st^1) + 1);
    if (b!=m && t[b]!=('0'+st)) ret = max(ret, dfs(a, b+1, st^1) + 1);
    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);
    cin>>n>>m>>s>>t;
    for (auto &i : s) i=i=='O'?'0':'1';
    for (auto &i : t) i=i=='O'?'0':'1';
    memset(dp, -1, sizeof dp);
    int res = 0;
    for (int i=0; i<n; i++) {
        for (int j=0; j<m; j++) {
            if (s[i] == '1') res = max(res, dfs(i+1,j,1)+1);
            if (t[j] == '1') res = max(res, dfs(i,j+1,1)+1);
        }
    }
    cout<<res<<'\n';
    return 0;
}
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

int dp[105];
string s;
set<string> A;
int sz;

int dfs(int idx) {
    if (idx == sz) {
        return 1;
    }
    if (dp[idx] >= 0) return dp[idx];
    string t;
    for (int i=idx; i<sz; i++) {
        t.pb(s[i]);
        if (A.count(t)) {
            if (dfs(i+1)) return 1;
        }
    }
    return dp[idx] = 0;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin>>s;
    sz = zmrl(s);
    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        string t; cin>>t; A.insert(t);
    }
    memset(dp, -1, sizeof(dp));
    cout<<dfs(0)<<'\n';
    return 0;
}
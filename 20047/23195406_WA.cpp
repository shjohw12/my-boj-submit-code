#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

string s,t;
int dp[10010][3];
char a,b;

int f(int x, int y) {
    if (dp[x][y] >= 0) return dp[x][y];
    int &ret = dp[x][y];
    if (!x) {
        if (!y) return ret = 1;
        if (f(x, y-1) && t[x+y-1] == (y==1 ? a : b)) return ret = 1;
        return ret = 0;
    }
    if (!y) {
        if (f(x-1, y) && t[x+y-1] == s[x-1]) return ret = 1;
        return ret = 0;
    }
    if (f(x, y-1) && t[x+y-1] == (y==1 ? a : b)) return ret = 1;
    if (f(x-1, y) && t[x+y-1] == s[x-1]) return ret = 1;
    return ret = 0;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    cin>>s>>t;
    int aa,bb; cin>>aa>>bb;
    a = s[aa], b = s[bb];
    putchar(a); putchar(b);
    s = s.substr(0,aa)+s.substr(aa+1,bb-aa-1)+s.substr(bb+1);
    memset(dp, -1, sizeof(dp));
    cout << (f(n-2, 2) ? "YES" : "NO") << '\n';
    return 0;
}
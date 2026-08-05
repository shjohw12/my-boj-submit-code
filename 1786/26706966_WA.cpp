#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int mod = 1e9+7;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    char s[1001001], t[1001001];
    cin.getline(s+1, 1001001); cin.getline(t+1, 1001001);
    int n = strlen(s+1), m = strlen(t+1);
    int h1=0, h2=0, exp=1;
    for (int i=1; i<=m; i++) {
        h1 += s[m-i+1]*exp%mod;
        if (h1 > mod) h1 -= mod;
        h2 += t[m-i+1]*exp%mod;
        if (h2 > mod) h2 -= mod;
        if (i<m) {
            exp<<=1;
            if (exp > mod) exp -= mod;
        }
    }
    vector<int> res;
    for (int i=1; i<=n-m+1; i++) {
        if (i > 1) {
            h1 -= s[i-1]*exp%mod;
            if (h1 < 0) h1 += mod;
            h1<<=1;
            if (h1 >= mod) h1 -= mod;
            h1 += s[i+m-1];
            if (h1 >= mod) h1 -= mod;
        }
        if (h1==h2) res.pb(i);
    }
    cout<<sz(res)<<'\n';
    for (auto &i : res) cout<<i<<' ';
    cout<<'\n';
    return 0;
}
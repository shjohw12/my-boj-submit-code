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

int fail[5050];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    string s; cin>>s;
    int n = sz(s);
    int res = 0;
    for (int i=1, j=0; i<n; i++) {
        while (j && s[i] != s[j]) j = fail[j-1];
        if (s[i] == s[j]) res = max(res, fail[i] = ++j);
    }
    cout<<res<<'\n';
    return 0;
}
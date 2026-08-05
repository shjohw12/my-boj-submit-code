#include<bits/stdc++.h>
// #define int long long
#define double long double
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



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    string s; cin>>s;
    int n = sz(s);
    vector<int> Idx[26];
    vector<int> apart[5050];
    for (int i=0; i<n; i++) {
        Idx[s[i]-'a'].pb(i);
    }
    for (int k=0; k<26; k++) {
        for (int i=0; i<sz(Idx[k])-1; i++) {
            for (int j=i+1; j<sz(Idx[k]); j++) {
                apart[Idx[k][j] - Idx[k][i]].pb(Idx[k][i]);
            }
        }
    }
    for (int i=1; i<n; i++) sort(all(apart[i]));
    int res = 0;
    for (int i=1; i<n; i++) {
        if (!sz(apart[i])) continue;
        int prv = apart[i].front();
        auto it = apart[i].begin() + 1;
        int cnt = 1;
        while (it != apart[i].end()) {
            if (*it - prv == 1) {
                ++cnt;
            }
            else {
                res = max(res, cnt);
                cnt = 1;
            }
            prv = *(it++);
        }
        res = max(res, cnt);
    }
    cout<<res<<'\n';
    return 0;
}
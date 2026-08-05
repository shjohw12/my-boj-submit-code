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
using ti = tuple<int,int,string>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    map<string, int> mp;
    int n,m; cin>>n>>m;
    while (n--) {
        string s; cin>>s;
        if (sz(s) >= m) {
            ++mp[s];
        }
    }
    set<ti> se;
    for (auto &i : mp) {
        se.insert(mt(-i.y, -sz(i.x), i.x));
    }
    for (auto &[_,__,i] : se) cout<<i<<'\n';
    return 0;
}
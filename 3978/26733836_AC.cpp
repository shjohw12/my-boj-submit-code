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

int n,m,k;
unordered_set<string> se;


bool getres(string &res, int idx) {
    if (idx == m) {
        return se.count(res) ? 0 : 1;
    }
    for (int j=0; j<k; j++) {
        res.pb('a'+j);
        if (getres(res, idx+1)) return true;
        res.pop_back();
    }
    return false;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        cin>>n>>m>>k;
        string s; cin>>s;
        if (m>n || k==1) {
            while (m--) cout<<'a';
            cout<<'\n';
            continue;
        }
        se.clear();
        for (int i=0; i<=n-m; i++) {
            se.insert(s.substr(i, m));
        }
        string res;
        getres(res, 0);
        cout<<res<<'\n';
    }
    return 0;
}
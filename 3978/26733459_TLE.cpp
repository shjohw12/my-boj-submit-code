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
unordered_multiset<string> se[105];

void getres(string &res) {
    for (int i=0; i<m; i++) {
        string t = res;
        t.pb('a');
        int cnt = se[i].count(t);
        int nxt = 0;
        for (int j=1; j<k; j++) {
            t.pop_back();
            t.pb('a'+j);
            if (se[i].count(t) < cnt) {
                cnt = se[i].count(t);
                nxt = j;
            }
        }
        res.pb('a'+nxt);
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        cin>>n>>m>>k;
        if (m>n || k==1) {
            while (m--) cout<<'a';
            cout<<'\n';
            continue;
        }
        for (int i=0; i<m; i++) se[i].clear();
        string s; cin>>s;
        for (int i=0; i<=n-m; i++) {
            if (se[m-1].count(s.substr(i, m))) continue;
            string t;
            for (int j=0; j<m; j++) {
                t.pb(s[i+j]);
                se[j].insert(t);
            }
        }
        string res;
        getres(res);
        cout<<res<<'\n';
    }
    return 0;
}
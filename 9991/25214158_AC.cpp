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

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int w,n; cin>>w>>n;
    vector<pair<string, int> > v(w);
    for (int i=0; i<w; i++) {
        cin>>v[i].fi;
        v[i].se = i+1;
    }
    sort(ahen(v));
    for (int i=1; i<=n; i++) {
        int k; string s; cin>>k>>s;
        int sz = zmrl(s);
        int idx = lower_bound(ahen(v), mp(s, 0LL)) - v.begin();
        if (idx+k-1 < w && v[idx+k-1].fi.substr(0, sz) == s) {
            cout<<v[idx+k-1].se<<'\n';
        }
        else cout<<-1<<'\n';
    }
    return 0;
}
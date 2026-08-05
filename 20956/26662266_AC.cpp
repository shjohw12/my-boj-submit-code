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



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,m; cin>>n>>m;
    int A[100100];
    set<pi> lset;
    set<pi,greater<pi> > rset;
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        lset.insert(mp(-A[i], i));
        rset.insert(mp(A[i], i));
    }
    vector<int> res;
    int left = 1;
    while (m--) {
        int a,b;
        if (left) {
            auto it = lset.begin();
            a=it->x, b=it->y;
            res.pb(b);
            lset.erase(it);
            rset.erase(mp(-a, b));
        }
        else {
            auto it = rset.begin();
            a=it->x, b=it->y;
            res.pb(b);
            rset.erase(it);
            lset.erase(mp(-a, b));
        }
        if (a%7==0) left^=1;
    }
    for (auto &i : res) cout<<i<<'\n';
    return 0;
}
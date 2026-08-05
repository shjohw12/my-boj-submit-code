#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    string T; cin>>T;
    multiset<char> se;
    for (auto i : T) se.insert(i);
    int n; cin>>n;
    using P = pair<int,string>;
    vector<P> v(n);
    for (auto &[a,b] : v) cin>>a>>b;
    int res = inf;
    for (int i=1; i<1<<n; i++) {
        int cur = 0;
        multiset<char> te = se;
        for (int j=0; j<n; j++) {
            if (i & (1<<j)) {
                cur += v[j].first;
                for (auto k : v[j].second) {
                    auto it = te.find(k);
                    if (it != te.end()) te.erase(it);
                    if (sz(te) == 0) break;
                }
            }
            if (sz(te) == 0) break;
        }
        if (sz(te) == 0) {
            res = min(res, cur);
        }
    }
    if (res == inf) res = -1;
    cout<<res<<'\n';

    return 0;
}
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

    int n,T; cin>>n>>T;
    vector<int> v(n);
    for (auto &i : v) {
        int a,b; cin>>a>>b;
        i = a + b*T;
    }

    multiset<int> se;
    se.insert(v[0]);

    for (int i=1; i<n; i++) {
        auto it = se.lower_bound(v[i]);
        if (it == se.begin()) {
            se.insert(v[i]);
        }
        else {
            --it;
            se.erase(it);
            se.insert(v[i]);
        }
    }

    cout<<sz(se)<<'\n';

    return 0;
}
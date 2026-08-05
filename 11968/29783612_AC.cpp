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

    int n; cin>>n;
    set<int> se;
    for (int i=1; i<=2*n; i++) se.insert(i);

    vector<int> v;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        se.erase(a);
        v.push_back(a);
    }

    sort(all(v));
    int res = 0;
    for (int i=n-1; ~i; i--) {
        auto it = se.lower_bound(v[i]);
        if (it != se.end()) {
            ++res;
            se.erase(it);
        }
    }

    cout<<res<<'\n';

    return 0;
}
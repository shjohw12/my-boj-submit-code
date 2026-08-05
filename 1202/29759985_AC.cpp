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

    int n,k; cin>>n>>k;
    vector<pi> v(n);
    for (auto &[val,mass] : v) cin>>mass>>val;
    sort(all(v), greater<pi>());
    multiset<int> se;
    while (k--) {
        int a; cin>>a;
        se.insert(a);
    }

    int res = 0;

    for (auto &[val,mass] : v) {
        auto it = se.lower_bound(mass);
        if (it == se.end()) continue;
        res += val;
        se.erase(it);
    }

    cout<<res<<'\n';

    return 0;
}
#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,avx2,fma,tune=native")
#include<bits/stdc++.h>
// #define int ll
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
    set<pi> se1;
    set<pi> se2;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        se1.insert(pi(a, i));
        se2.insert(pi(i, a));
    }

    int res = 0;

    while (sz(se2)) {
        auto [idx, val] = *se2.begin();
        while (val) {
            auto it = se1.lower_bound(pi(val, idx));
            if (it == se1.end() || it->first != val) break;
            idx = it->second;
            se2.erase(pi(it->second, it->first));
            se1.erase(it);
            --val;
        }
        ++res;
    }

    cout<<res<<'\n';

    return 0;
}
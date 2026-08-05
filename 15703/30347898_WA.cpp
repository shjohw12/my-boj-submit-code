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
    multiset<int> se;

    for (int i=1; i<=n; i++) {
        int a; cin>>a; se.insert(a);
    }

    int res = 0, able = 0;

    while (sz(se)) {
        if (able == 0) {
            ++res;
            auto it = prev(se.end());
            able = *it; se.erase(it);
        }
        else {
            auto it = prev(se.end());
            able = min(able-1, *it);
            se.erase(it);
        }
    }

    cout<<res<<'\n';

    return 0;
}
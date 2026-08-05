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
    int res = 0;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        auto it = se.lower_bound(a);
        if (it == se.end() || *it != a) {
            ++res;
        }
        else {
            se.erase(it);
        }
        if (a > 1) se.insert(a-1);
    }

    cout<<res<<'\n';

    return 0;
}
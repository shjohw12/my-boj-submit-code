#include<bits/extc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

using namespace __gnu_pbds;
template<typename T>
using ordered_set = tree<T,null_type,less<T>,rb_tree_tag,tree_order_statistics_node_update>;
// order_of_key(k) : The number of items in a set that are strictly smaller than k
// find_by_order(k) : It returns an iterator to the k-th(0-based) element

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    vector<pi> v(n);
    for (int i=1; i<=2*n; i++) {
        int a; cin>>a;
        --a;
        if (v[a].first == 0) v[a].first = i;
        else v[a].second = i;
    }
    sort(all(v));

    int res = 0;

    ordered_set<int> se;

    for (auto [x,y] : v) {
        while (sz(se) && *se.begin() < x) se.erase(se.begin());
        res += se.order_of_key(y);
        se.insert(y);
    }

    cout<<res<<'\n';

    return 0;
}
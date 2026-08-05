#include<bits/extc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
using namespace __gnu_pbds;
template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
// order_of_key(k) : The number of items in a set that are strictly smaller than k
// find_by_order(k) : It returns an iterator to the k-th largest element
ordered_set<pi> se;

int A[100100];
int res[100100];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        se.insert(pi(a, i));
    }
    for (int i=1; i<=n; i++) cin>>A[i];


    for (int i=n; i; i--) {
        auto it = se.find_by_order(A[i]);
        res[i] = it->x;
        se.erase(it);
    }

    for (int i=1; i<=n; i++) cout<<res[i]<<'\n';
    return 0;
}
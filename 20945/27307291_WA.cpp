#include<bits/extc++.h>
// #define int long long
#define double long double
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

using namespace __gnu_pbds;
template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
// order_of_key(k) : The number of items in a set that are strictly smaller than k
// find_by_order(k) : It returns an iterator to the k-th largest element

int n;
int A[100100<<1];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);
    int k; cin>>n>>k;
    for (int i=1; i<=n; i++) cin>>A[i];
    memcpy(A+n+1, A+1, sizeof(int)*(n-1));
    int here = k;
    for (int le=0,ri=k-1; le<=ri;) {
        int mid = le+ri>>1;
        int lp=1, rp=0;
        ordered_set<int> se;
        int yes = 0;
        while (1) {
            while (rp-lp+1 < k-mid) {
                se.insert(A[++rp]);
            }
            int lo = *se.begin();
            int hi = *prev(se.end());
            int r = se.order_of_key(hi+1) - se.order_of_key(le);
            if (hi-lo+1 - r + max(0, k - (hi-lo+1)) <= mid) {
                yes = 1;
                break;
            }
            if (rp==2*n-1) break;
            se.erase(se.find(A[lp]));
            ++lp;
        }
        if (yes) {
            here=mid;
            ri=mid-1;
        }
        else {
            le=mid+1;
        }
    }
    cout<<here<<'\n';
    return 0;
}
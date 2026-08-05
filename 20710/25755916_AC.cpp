#include<bits/extc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using namespace __gnu_pbds;
using pi = pair<int,int>;
template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

struct node {
    int key, mn, mx, lchd, rchd;
};

struct query {
    int le, ri, idx;
};

node A[200200];
query Q[200200];
int res[200200];

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        cin>>A[i].lchd>>A[i].rchd>>A[i].key;
        A[i].mn = A[i].mx = A[i].key;
    }
    for (int i=n; i>=1; i--) {
        if (A[i].lchd) A[i].mn = A[A[i].lchd].mn;
        if (A[i].rchd) A[i].mx = A[A[i].rchd].mx;
    }
    int q; cin>>q;
    for (int i=1; i<=q; i++) {
        cin>>Q[i].le>>Q[i].ri;
        Q[i].idx = i;
    }
    ordered_set<pi> mns, mxs, curs;
    for (int i=1; i<=n; i++) {
        mns.insert(mp(A[i].mn, i));
        mxs.insert(mp(A[i].mx, i));
    }
    sort(A+1, A+n+1, [](node &n1, node &n2) {
        return n1.mn > n2.mn;
    });
    sort(Q+1, Q+q+1, [](query &q1, query &q2) {
        return q1.le > q2.le;
    });
    int it = 1;
    for (int i=1; i<=q; i++) {
        while (it <= n && A[it].mn >= Q[i].le) {
            curs.insert(mp(A[it].mx, it));
            ++it;
        }
        int cnt_intersect = mns.order_of_key(mp(Q[i].ri, n+1)) - mxs.order_of_key(mp(Q[i].le, 0));
        int cnt_inside = curs.order_of_key(mp(Q[i].ri, n+1));
        int cnt = cnt_intersect - cnt_inside;
        res[Q[i].idx] = 2*cnt + 1;
    }
    for (int i=1; i<=q; i++) cout<<res[i]<<'\n';
    return 0;
}
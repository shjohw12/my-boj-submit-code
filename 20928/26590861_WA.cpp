#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,M; cin>>n>>M;
    int P[100100];
    int X[100100];
    for (int i=1; i<=n; i++) cin>>P[i];
    for (int i=1; i<=n; i++) cin>>X[i];
    int tree[100100<<1];
    memset(tree, 0x3f, sizeof tree);
    auto minq = [&](int le, int ri) {
        int ret = inf;
        for (le+=n-1, ri+=n-1; le<=ri; le>>=1, ri>>=1) {
            if (le&1) ret = min(ret, tree[le++]);
            if (~ri&1) ret = min(ret, tree[ri--]);
        }
        return ret;
    };
    auto update = [&](int idx, int val) {
        tree[idx+=n-1] = val;
        for (idx>>=1; idx; idx>>=1) {
            tree[idx] = min(tree[idx<<1], tree[idx<<1|1]);
        }
    };
    for (int i=n; i; i--) {
        int val = inf;
        if (P[i] >= M) val = 0;
        else if (P[i] + X[i] >= M) val = 1;
        else {
            int idx = upper_bound(P+i+1, P+n+1, P[i]+X[i]) - P - 1;
            if (idx > i && idx <= n) {
                val = min(val, minq(i+1, idx));
                tree[i] = min(tree[i], minq(i+1, idx));
            }
        }
        if (val < inf) update(i, val);
    }
    if (tree[n] == inf) tree[n] = -1;
    cout<<tree[n]<<'\n';
    return 0;
}
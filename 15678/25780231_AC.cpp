#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int n;

void update(int idx, int val, int *T) {
    T[idx+=n] = val;
    for (idx>>=1; idx; idx>>=1) T[idx] = max(T[idx<<1], T[idx<<1|1]);
}

int maxq(int le, int ri, int *T) {
    ri = min(ri, n+1);
    int ret = minf;
    for (le+=n, ri+=n; le<=ri; le>>=1, ri>>=1) {
        if (le&1) ret = max(ret, T[le++]);
        if (~ri&1) ret = max(ret, T[ri--]);
    }
    return ret;
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int D; cin>>n>>D;
    int A[100100];
    int tree[100100<<1];
    for (int i=1; i<=n; i++) cin>>A[i];
    memset(tree, 0xc0, sizeof tree);
    update(n+1, 0, tree);
    int res = minf;
    for (int i=n; i>=1; i--) {
        int cur = A[i] + max(0LL, maxq(i+1, i+D, tree));
        res = max(res, cur);
        update(i, cur, tree);
    }
    cout<<res<<'\n';
    return 0;
}
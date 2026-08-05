#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int inf = 1e9;

int n, tree[1000100];

void update(int idx, int val) {
    tree[idx+=n-1] = val;
    for (idx>>=1; idx; idx>>=1) {
        tree[idx] = min(tree[idx<<1], tree[idx<<1|1]);
    }
}

int solve(int le, int ri) {
    int ret = inf;
    for (le+=n-1, ri+=n-1; le<=ri; le>>=1, ri>>=1) {
        if (le&1) ret = min(ret, tree[le++]);
        if (~ri&1) ret = min(ret, tree[ri--]);
    }
    return ret;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin>>n;
    int getidx[500500], getidx2[500500];
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        getidx[a] = i;
    }
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        getidx2[a] = i;
    }
    for (int i=1; i<2*n; i++) tree[i] = inf;
    int res = 0;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        if (solve(1, getidx[a]-1) >= getidx2[a]) res++;
        update(getidx[a], getidx2[a]);
    }
    cout << res << '\n';
    return 0;
}
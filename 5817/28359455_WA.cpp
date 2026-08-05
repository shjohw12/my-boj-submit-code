#include<bits/stdc++.h>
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

int Idx[200200];
pi tree[200200<<1];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,m; cin>>n>>m;
    for (int i=1; i<=n; i++) {
        cin>>Idx[i];
        tree[Idx[i]+n-1] = pi(i, i);
    }
    for (int i=n-1; i; i--) {
        tree[i].x = min(tree[i<<1].x, tree[i<<1|1].x);
        tree[i].y = max(tree[i<<1].x, tree[i<<1|1].y);
    }

    auto query = [&](int le, int ri) {
        pi ret = pi(inf, minf);
        for (le+=n-1, ri+=n-1; le<=ri; le>>=1, ri>>=1) {
            if (le&1) {
                ret.x = min(ret.x, tree[le].x);
                ret.y = max(ret.y, tree[le].y);
                ++le;
            }
            if (~ri&1) {
                ret.x = min(ret.x, tree[ri].x);
                ret.y = max(ret.y, tree[ri].y);
                --ri;
            }
        }
        return ret;
    };

    auto update = [&](int idx, int val) {
        tree[idx+=n-1] = pi(val, val);
        for (idx>>=1; idx; idx>>=1) {
            tree[idx].x = min(tree[idx<<1].x, tree[idx<<1|1].x);
            tree[idx].y = max(tree[idx<<1].y, tree[idx<<1|1].y);
        }
    };

    while (m--) {
        int t,a,b; cin>>t>>a>>b;
        if (t == 2) {
            pi ret = query(a,b);
            assert(ret.x >= 1 && ret.x <= n);
            assert(ret.y >= 1 && ret.y <= n);
            if (ret.y - ret.x == b-a) {
                cout<<"YES"<<'\n';
            }
            else {
                cout<<"NO"<<'\n';
            }
        }
        else {
            int aa = Idx[a], bb = Idx[b];
            update(aa, b);
            update(bb, a);
            swap(Idx[a], Idx[b]);
        }
    }
    return 0;
}
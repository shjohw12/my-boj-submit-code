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
using ti = tuple<int,int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int sz;
int tree[300300<<1];
queue<int> unused[300300];

void update(int idx, int val) {
    tree[idx+=sz-1] = val;
    for (idx>>=1; idx; idx>>=1) {
        tree[idx] = min(tree[idx<<1], tree[idx<<1|1]);
    }
}

int minq(int le, int ri) {
    int ret = inf;
    for (le+=sz-1, ri+=sz-1; le<=ri; le>>=1, ri>>=1) {
        if (le&1) ret = min(ret, tree[le++]);
        if (~ri&1) ret = min(ret, tree[ri--]);
    }
    return ret;
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    ti A[100100];
    vector<int> zip;
    zip.pb(-1);
    for (int i=1; i<=n; i++) {
        int h,le,ri; cin>>h>>le>>ri;
        zip.pb(le); zip.pb(ri);
        A[i] = mt(h, le, ri);
    }
    sort(A+1, A+n+1, greater<ti>());
    int q; cin>>q;
    pi Q[100100];
    for (int i=1; i<=q; i++) {
        int x,p; cin>>x>>p;
        zip.pb(x);
        Q[i] = mp(x, p);
    }
    sort(ahen(zip));
    zip.erase(unique(ahen(zip)), zip.end());
    sz = zmrl(zip) - 1;
    memset(tree, 0x3f, sizeof tree);
    vector<bool> flag(sz+5, 0);
    for (int i=1; i<=q; i++) {
        int x = Q[i].fi;
        Q[i].fi = x = lower_bound(ahen(zip), x) - zip.begin();
        if (flag[x]) {
            unused[x].push(i);
            continue;
        }
        flag[x] = true;
        update(x, i);
    }
    vector<int> res(q+5, 0);
    for (int i=1; i<=n; i++) {
        auto [h, le, ri] = A[i];
        le = lower_bound(ahen(zip), le) - zip.begin();
        ri = lower_bound(ahen(zip), ri) - zip.begin();
        int idx = minq(le, ri);
        if (idx == inf) continue;
        res[idx]++;
        if (!--Q[idx].se) {
            int x = Q[idx].fi;
            if (!zmrl(unused[x])) {
                update(x, inf);
            }
            else {
                int nidx = unused[x].front(); unused[x].pop();
                update(x, nidx);
            }
        }
    }
    for (int i=1; i<=q; i++) cout<<res[i]<<'\n';
    return 0;
}
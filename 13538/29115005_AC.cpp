#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

struct node {
    int le,ri,val;
};

node tree[25*500500];
int sz = 1;

int root[500500];

void init(int nidx, int st, int en) {
    if (st == en) return;
    init(tree[nidx].le = sz++, st, st+en>>1);
    init(tree[nidx].ri = sz++, (st+en>>1)+1, en);
}

void update(int nidx, int st, int en, int uidx, int val) {
    tree[nidx].val += val;
    if (st == en) return;

    if (uidx <= (st+en>>1)) {
        int lidx = tree[nidx].le;
        tree[tree[nidx].le = sz] = tree[lidx];
        update(sz++, st, st+en>>1, uidx, val);
    }
    else {
        int ridx = tree[nidx].ri;
        tree[tree[nidx].ri = sz] = tree[ridx];
        update(sz++, (st+en>>1)+1, en, uidx, val);
    }
}

int sumq(int nidx, int st, int en, int le, int ri) {
    if (ri < st || le > en || le > ri) return 0;
    if (le <= st && en <= ri) return tree[nidx].val;
    return sumq(tree[nidx].le, st, st+en>>1, le, ri) + sumq(tree[nidx].ri, (st+en>>1)+1, en, le, ri);
}

int solve(int lidx, int ridx, int x) {
    int ret = 0;
    for (int i=18; ~i; i--) {
        if (x & (1<<i)) {
            int val = tree[tree[ridx].le].val - tree[tree[lidx].le].val;
            if (val > 0) {
                lidx = tree[lidx].le;
                ridx = tree[ridx].le;
            }
            else {
                ret |= (1<<i);
                lidx = tree[lidx].ri;
                ridx = tree[ridx].ri;
            }
        }
        else {
            int val = tree[tree[ridx].ri].val - tree[tree[lidx].ri].val;
            if (val > 0) {
                ret |= (1<<i);
                lidx = tree[lidx].ri;
                ridx = tree[ridx].ri;
            }
            else {
                lidx = tree[lidx].le;
                ridx = tree[ridx].le;
            }
        }
    }
    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    const int mx = (1<<19)-1;


    init(0, 0, mx);

    int q; cin>>q;
    int cnt = 0;
    while (q--) {
        int type; cin>>type;
        if (type == 1) {
            tree[root[cnt+1] = sz] = tree[root[cnt]];
            ++cnt;
            int x; cin>>x;
            update(sz++, 0, mx, x, 1);
        }
        else if (type == 2) {
            int l,r,x; cin>>l>>r>>x;
            cout<<solve(root[l-1], root[r], x)<<'\n';
        }
        else if (type == 3) {
            int k; cin>>k;
            sz = root[cnt-k+1];
            cnt -= k;
        }
        else if (type == 4) {
            int l,r,x; cin>>l>>r>>x;
            int ret = sumq(root[r], 0, mx, 0, x) - sumq(root[l-1], 0, mx, 0, x);
            cout<<ret<<'\n';
        }
        else {
            int l,r,k; cin>>l>>r>>k;
            int here = -1;
            for (int le=0, ri=mx; le<=ri;) {
                int mid = (le+ri)/2;
                int ret = sumq(root[r], 0, mx, 0, mid) - sumq(root[l-1], 0, mx, 0, mid);
                if (ret >= k) {
                    here = mid;
                    ri = mid-1;
                }
                else {
                    le = mid+1;
                }
            }
            assert(~here);
            cout<<here<<'\n';
        }
    }
    return 0;
}
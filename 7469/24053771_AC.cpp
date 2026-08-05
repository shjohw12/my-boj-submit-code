#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

struct node {
    int le,ri,val;
};

int root[100100];
vector<node> nv;
int sz;

void init(int nidx, int st, int en) {
    if (st==en) return;
    nv.pb({0,0,0});
    nv[nidx].le=zmrl(nv)-1;
    init(nv[nidx].le, st, st+en>>1);
    nv.pb({0,0,0});
    nv[nidx].ri=zmrl(nv)-1;
    init(nv[nidx].ri, (st+en>>1)+1, en);
}

void update(int nidx, int st, int en, int uidx) {
    if (st==en) return;
    int mid=st+en>>1;
    if (uidx<=mid) {
        int lidx=nv[nidx].le;
        nv.pb({nv[lidx].le, nv[lidx].ri, nv[lidx].val+1});
        update(nv[nidx].le=zmrl(nv)-1, st, mid, uidx);
    }
    else {
        int ridx=nv[nidx].ri;
        nv.pb({nv[ridx].le, nv[ridx].ri, nv[ridx].val+1});
        update(nv[nidx].ri=zmrl(nv)-1, mid+1, en, uidx);
    }
}

int Find(node &top, node &down, int st, int en, int k) {
    if (st==en) return st;
    int p = nv[top.le].val - nv[down.le].val;
    if (k<=p) return Find(nv[top.le], nv[down.le], st, st+en>>1, k);
    return Find(nv[top.ri], nv[down.ri], (st+en>>1)+1, en, k-p);
}

int Find(int top, int down, int k) {
    return Find(nv[root[top]], nv[root[down-1]], 0, sz-1, k);
}



signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    int A[100100];
    vector<int> zip;
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        zip.pb(A[i]);
    }
    sort(ahen(zip));
    zip.erase(unique(ahen(zip)), zip.end());
    sz = zmrl(zip);
    nv.pb({0,0,0});
    init(0,0,sz-1);
    for (int i=1; i<=n; i++) {
        nv.pb({nv[root[i-1]].le, nv[root[i-1]].ri, nv[root[i-1]].val});
        root[i]=zmrl(nv)-1;
        int idx = lower_bound(ahen(zip), A[i]) - zip.begin();
        nv[root[i]].val+=1;
        update(root[i], 0, sz-1, idx);
    }
    while (m--) {
        int a,b,c; cin>>a>>b>>c;
        cout<<zip[Find(b,a,c)]<<'\n';
    }
    return 0;
}
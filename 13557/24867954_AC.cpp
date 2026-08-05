#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int inf = 1e18, minf = -1e18;

struct node {
    int pf,sf,val,all;
};

int n;
int A[100100];
int maxtree[100100<<1];
int mintree[100100<<1];
node sumtree[100100<<2];

int maxquery(int le, int ri) {
    int ret = minf;
    for (le+=n+1, ri+=n+1; le<=ri; le>>=1, ri>>=1) {
        if (le&1) ret = max(ret, maxtree[le++]);
        if (~ri&1) ret = max(ret, maxtree[ri--]);
    }
    return ret;
}

int minquery(int le, int ri) {
    int ret = inf;
    for (le+=n+1, ri+=n+1; le<=ri; le>>=1, ri>>=1) {
        if (le&1) ret = min(ret, mintree[le++]);
        if (~ri&1) ret = min(ret, mintree[ri--]);
    }
    return ret;
}

node init(int nidx, int st, int en) {
    if (st == en) {
        return sumtree[nidx] = {A[st], A[st], A[st], A[st]};
    }
    node ln = init(nidx<<1, st, st+en>>1);
    node rn = init(nidx<<1|1, (st+en>>1)+1, en);
    return sumtree[nidx] =
    {max(ln.pf, ln.all+rn.pf), max(rn.sf, rn.all+ln.sf), max(ln.sf+rn.pf, max(ln.val, rn.val)), ln.all+rn.all};
}

node sumquery(int nidx, int st, int en, int le, int ri) {
    if (en < le || st > ri) {
        return {minf, minf, minf, 0};
    }
    if (le <= st && en <= ri) return sumtree[nidx];
    node ln = sumquery(nidx<<1, st, st+en>>1, le, ri);
    node rn = sumquery(nidx<<1|1, (st+en>>1)+1, en, le, ri);
    return {max(ln.pf, ln.all+rn.pf), max(rn.sf, rn.all+ln.sf), max(ln.sf+rn.pf, max(ln.val, rn.val)), ln.all+rn.all};
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=1; i<=n; i++) {
        mintree[i+n+1] = maxtree[i+n+1] = maxtree[i+n] + A[i];
    }
    for (int i=n; i; i--) {
        mintree[i] = min(mintree[i<<1], mintree[i<<1|1]);
        maxtree[i] = max(maxtree[i<<1], maxtree[i<<1|1]);
    }
    init(1, 1, n);
    int m; cin>>m;
    while (m--) {
        int x1,y1,x2,y2; cin>>x1>>y1>>x2>>y2;
        if (x2<=y1) {
            int res = maxquery(x2,y2)-minquery(x1-1,x2-1);
            res = max(res, maxquery(y1,y2)-minquery(x1-1,y1-1));
            res = max(res, sumquery(1, 1, n, x2, y1).val);
            cout<<res<<'\n';
        }
        else {
            cout<<maxquery(x2,y2)-minquery(x1-1,y1-1)<<'\n';
        }
    }
    return 0;
}
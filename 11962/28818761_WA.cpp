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
const int N = 200200;

struct node {
    int val,lazy;
};

int A[N];
node mintree[N<<2];
node sumtree[N<<2];

void init(int nidx, int st, int en) {
    if (st == en) {
        mintree[nidx].val = sumtree[nidx].val = A[st];
        return;
    }
    init(nidx<<1, st, st+en>>1);
    init(nidx<<1|1, (st+en>>1)+1, en);
    sumtree[nidx].val = sumtree[nidx<<1].val + sumtree[nidx<<1|1].val;
    mintree[nidx].val = min(mintree[nidx<<1].val, mintree[nidx<<1|1].val);
}

void prop(int nidx, int st, int en) {
    if (!sumtree[nidx].lazy) return;
    sumtree[nidx].val += (en-st+1)*sumtree[nidx].lazy;
    mintree[nidx].val += mintree[nidx].lazy;
    if (st != en) {
        sumtree[nidx<<1].lazy += sumtree[nidx].lazy;
        sumtree[nidx<<1|1].lazy += sumtree[nidx].lazy;
        mintree[nidx<<1].lazy += mintree[nidx].lazy;
        mintree[nidx<<1|1].lazy += mintree[nidx].lazy;
    }
    sumtree[nidx].lazy = mintree[nidx].lazy = 0;
}

void update(int nidx, int st, int en, int le, int ri, int val) {
    prop(nidx, st, en);
    if (st > ri || en < le || le > ri) return;
    if (le <= st && en <= ri) {
        sumtree[nidx].val += (en-st+1)*val;
        mintree[nidx].val += val;
        if (st != en) {
            sumtree[nidx<<1].lazy += val;
            sumtree[nidx<<1|1].lazy += val;
            mintree[nidx<<1].lazy += val;
            mintree[nidx<<1|1].lazy += val;
        }
        return;
    }
    update(nidx<<1, st, st+en>>1, le, ri, val);
    update(nidx<<1|1, (st+en>>1)+1, en, le, ri, val);
    sumtree[nidx].val = sumtree[nidx<<1].val + sumtree[nidx<<1|1].val;
    mintree[nidx].val = min(mintree[nidx<<1].val, mintree[nidx<<1|1].val);
}

int sumq(int nidx, int st, int en, int le, int ri) {
    prop(nidx, st, en);
    if (st > ri || en < le || le > ri) return 0;
    if (le <= st && en <= ri) return sumtree[nidx].val;
    return sumq(nidx<<1, st, st+en>>1, le, ri) + sumq(nidx<<1|1, (st+en>>1)+1, en, le, ri);
}

int minq(int nidx, int st, int en, int le, int ri) {
    prop(nidx, st, en);
    if (st > ri || en < le || le > ri) return inf;
    if (le <= st && en <= ri) return mintree[nidx].val;
    return min(minq(nidx<<1, st, st+en>>1, le, ri), minq(nidx<<1|1, (st+en>>1)+1, en, le, ri));
}



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,q; cin>>n>>q;
    for (int i=1; i<=n; i++) cin>>A[i];
    memset(mintree, 0x3f, sizeof mintree);
    init(1,1,n);

    while (q--) {
        char type; cin>>type;
        if (type == 'M') {
            int a,b; cin>>a>>b;
            cout<<minq(1,1,n,a,b)<<'\n';
        }
        else if (type == 'P') {
            int a,b,c; cin>>a>>b>>c;
            update(1,1,n,a,b,c);
        }
        else {
            int a,b; cin>>a>>b;
            cout<<sumq(1,1,n,a,b)<<'\n';
        }
    }

    return 0;
}
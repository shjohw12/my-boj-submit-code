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
    int sum,mn,lazy;
};


int A[N];
node tree[N<<2];

void init(int nidx, int st, int en) {
    if (st == en) {
        tree[nidx].sum = tree[nidx].mn = A[st];
        return;
    }

    init(nidx<<1, st, st+en>>1);
    init(nidx<<1|1, (st+en>>1)+1, en);

    tree[nidx].sum = tree[nidx<<1].sum + tree[nidx<<1|1].sum;
    tree[nidx].mn = min(tree[nidx<<1].mn, tree[nidx<<1|1].mn);
}

void prop(int nidx, int st, int en) {
    if (!tree[nidx].lazy) return;

    tree[nidx].sum += (en-st+1)*tree[nidx].lazy;
    tree[nidx].mn += tree[nidx].lazy;

    if (st != en) {
        tree[nidx<<1].lazy += tree[nidx].lazy;
        tree[nidx<<1|1].lazy += tree[nidx].lazy;
    }

    tree[nidx].lazy = 0;
}

void update(int nidx, int st, int en, int le, int ri, int val) {
    prop(nidx, st, en);
    if (st > ri || en < le || le > ri) return;
    if (le <= st && en <= ri) {
        tree[nidx].sum += (en-st+1)*val;
        tree[nidx].mn += val;
        if (st != en) {
            tree[nidx<<1].lazy += val;
            tree[nidx<<1|1].lazy += val;
        }
        return;
    }
    update(nidx<<1, st, st+en>>1, le, ri, val);
    update(nidx<<1|1, (st+en>>1)+1, en, le, ri, val);

    tree[nidx].sum = tree[nidx<<1].sum + tree[nidx<<1|1].sum;
    tree[nidx].mn = min(tree[nidx<<1].mn, tree[nidx<<1|1].mn);
}

int sumq(int nidx, int st, int en, int le, int ri) {
    prop(nidx, st, en);
    if (st > ri || en < le || le > ri) return 0;
    if (le <= st && en <= ri) return tree[nidx].sum;
    return sumq(nidx<<1, st, st+en>>1, le, ri) + sumq(nidx<<1|1, (st+en>>1)+1, en, le, ri);
}

int minq(int nidx, int st, int en, int le, int ri) {
    prop(nidx, st, en);
    if (st > ri || en < le || le > ri) return inf;
    if (le <= st && en <= ri) return tree[nidx].mn;
    return min(minq(nidx<<1, st, st+en>>1, le, ri), minq(nidx<<1|1, (st+en>>1)+1, en, le, ri));
}



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,q; cin>>n>>q;
    for (int i=1; i<=n; i++) cin>>A[i];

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
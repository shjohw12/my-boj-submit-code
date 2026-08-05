#include<bits/stdc++.h>
#define zmrl(x) int((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

struct node {
    int pre, suf, val, all;
};

int n,u,v;
node tree[100100<<1];

int update(int idx, int val) {
    idx+=n-1;
    tree[idx].pre = tree[idx].suf = tree[idx].val = tree[idx].all = val*u+v;
    for (idx>>=1; idx; idx>>=1) {
        tree[idx].pre = max(tree[idx<<1].pre, tree[idx<<1].all+tree[idx<<1|1].pre);
        tree[idx].suf = max(tree[idx<<1|1].suf, tree[idx<<1|1].all+tree[idx<<1].suf);
        tree[idx].val = max(tree[idx<<1].suf+tree[idx<<1|1].pre, max(tree[idx<<1].val, tree[idx<<1|1].val));
        tree[idx].all = tree[idx<<1].all + tree[idx<<1|1].all;
    }
}

node solve(int le, int ri) {
    if (le==ri) {
        return tree[le+n-1];
    }
    node L = solve(le, le+ri>>1), R = solve((le+ri>>1)+1, ri);
    return {max(L.pre, L.all+R.pre), max(R.suf, R.all+L.suf), max(L.suf+R.pre, max(L.val, R.val)), L.all+R.all};
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int q; cin>>n>>q>>u>>v;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        tree[i+n-1].pre=tree[i+n-1].suf=tree[i+n-1].val=tree[i+n-1].all=a*u+v;
    }
    for (int idx=n-1; idx; idx--) {
        tree[idx].pre = max(tree[idx<<1].pre, tree[idx<<1].all+tree[idx<<1|1].pre);
        tree[idx].suf = max(tree[idx<<1|1].suf, tree[idx<<1|1].all+tree[idx<<1].suf);
        tree[idx].val = max(tree[idx<<1].suf+tree[idx<<1|1].pre, max(tree[idx<<1].val, tree[idx<<1|1].val));
        tree[idx].all = tree[idx<<1].all + tree[idx<<1|1].all;
    }
    while (q--) {
        int c,a,b; cin>>c>>a>>b;
        if (c) {
            update(a,b);
        }
        else {
            cout<<solve(a,b).val-v<<'\n';
        }
    }
    return 0;
}
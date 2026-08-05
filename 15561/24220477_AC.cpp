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
const int minf = -1e9;

struct Data {
    int pre, suf, val, all;
};

Data tree[100100<<2];

Data update(int node, int st, int en, int idx, int val) {
    if (idx < st || idx > en) return tree[node];
    if (st==en) {
        return tree[node] = {val,val,val,val};
    }
    Data L = update(node<<1, st, st+en>>1, idx, val);
    Data R = update(node<<1|1, (st+en>>1)+1, en, idx, val);
    return tree[node] = {max(L.pre,L.all+R.pre), max(R.suf,R.all+L.suf), max(L.suf+R.pre, max(L.val,R.val)), L.all+R.all};
}

Data solve(int node, int st, int en, int le, int ri) {
    if (ri < st || le > en || le > ri) return {minf, minf, minf, 0};
    if (le <= st && en <= ri) return tree[node];
    Data L = solve(node<<1, st, st+en>>1, le, ri);
    Data R = solve(node<<1|1, (st+en>>1)+1, en, le, ri);
    return {max(L.pre,L.all+R.pre), max(R.suf,R.all+L.suf), max(L.suf+R.pre, max(L.val,R.val)), L.all+R.all};
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,q,u,v; cin>>n>>q>>u>>v;
    for (int i=1; i<=n<<2; i++) tree[i]={minf,minf,minf,0};
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        update(1, 1, n, i, a*u+v);
    }
    while (q--) {
        int c,a,b; cin>>c>>a>>b;
        if (c) {
            update(1, 1, n, a, b*u+v);
        }
        else {
            cout<<solve(1, 1, n, a, b).val-v<<'\n';
        }
    }
    return 0;
}
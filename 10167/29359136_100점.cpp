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
    int pf,sf,mx,all;
};

node tree[3030<<2];

void update(int nidx, int st, int en, int idx, int val) {
    if (st == en) {
        tree[nidx].pf += val;
        tree[nidx].sf += val;
        tree[nidx].mx += val;
        tree[nidx].all += val;
        return;
    }
    if (idx <= st+en>>1) update(nidx<<1, st, st+en>>1, idx, val);
    else update(nidx<<1|1, (st+en>>1)+1, en, idx, val);
    node &ln = tree[nidx<<1], &rn = tree[nidx<<1|1];
    tree[nidx] = {max(ln.pf, ln.all+rn.pf), max(rn.sf, rn.all+ln.sf),
    max(ln.sf+rn.pf, max(ln.mx, rn.mx)), ln.all+rn.all};
}

node sumq(int nidx, int st, int en, int le, int ri) {
    if (en < le || st > ri || le > ri) {
        return {minf, minf, minf, 0};
    }
    if (le <= st && en <= ri) return tree[nidx];
    node ln = sumq(nidx<<1, st, st+en>>1, le, ri);
    node rn = sumq(nidx<<1|1, (st+en>>1)+1, en, le, ri);
    return {max(ln.pf, ln.all+rn.pf), max(rn.sf, rn.all+ln.sf),
    max(ln.sf+rn.pf, max(ln.mx, rn.mx)), ln.all+rn.all};
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    using ti = tuple<int,int,int>;
    vector<ti> input(n);

    vector<int> zip;
    for (auto &[x,y,w] : input) {
        cin>>x>>y>>w;
        zip.push_back(y);
    }
    sort(all(input));

    sort(all(zip));
    zip.erase(unique(all(zip)), zip.end());

    int sz = sz(zip);

    int res = 0;

    for (int i=0; i<n; i++) {
        if (i > 0 && get<0>(input[i]) == get<0>(input[i-1])) continue;
        memset(tree, 0, sizeof tree);
        for (int j=i; j<n; j++) {
            int y = get<1>(input[j]);
            int idx = lower_bound(all(zip), y) - zip.begin();
            update(1, 0, sz-1, idx, get<2>(input[j]));
            if (j < n-1 && get<0>(input[j]) == get<0>(input[j+1])) continue;
            res = max(res, sumq(1, 0, sz-1, 0, sz-1).mx);
        }
    }

    cout<<res<<'\n';

    return 0;
}
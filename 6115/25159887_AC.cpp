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
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int tree[100100<<2];

void update(int node, int st, int en, int idx, int val) {
    if (st==en) {
        tree[node] += val;
        return;
    }
    if (idx <= (st+en>>1)) {
        update(node<<1, st, st+en>>1, idx, val);
    }
    else {
        update(node<<1|1, (st+en>>1)+1, en, idx, val);
    }
    tree[node] = tree[node<<1]+tree[node<<1|1];
}

int Find(int node, int st, int en, int idx) {
    if (!tree[node]) return -1;
    if (st==en) {
        return tree[node] ? st : -1;
    }
    if (idx <= (st+en>>1)) {
        return Find(node<<1, st, st+en>>1, idx);
    }
    if (idx > en) {
        return tree[node<<1|1] ? Find(node<<1|1, (st+en>>1)+1, en, idx) : Find(node<<1, st, st+en>>1, idx);
    }
    return max(Find(node<<1, st, st+en>>1, idx), Find(node<<1|1, (st+en>>1)+1, en, idx));
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    vector<int> zip;
    pii A[100100];
    // <price, deadline>
    for (int i=1; i<=n; i++) {
        cin>>A[i].se>>A[i].fi;
        zip.pb(A[i].se);
    }
    sort(A+1, A+n+1, greater<pii>());
    sort(ahen(zip));
    zip.erase(unique(ahen(zip)), zip.end());
    int sz = zmrl(zip);
    update(1, 1, sz, 1, zip[0]);
    for (int i=1; i<sz; i++) {
        update(1, 1, sz, i+1, zip[i]-zip[i-1]);
    }
    int res = 0;
    for (int i=1; i<=n; i++) {
        int idx = lower_bound(ahen(zip), A[i].se) - zip.begin() + 1;
        idx = Find(1, 1, sz, idx);
        if (idx == -1) continue;
        res += A[i].fi;
        update(1, 1, sz, idx, -1);
    }
    cout<<res<<'\n';
    return 0;
}
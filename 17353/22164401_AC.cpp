#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int A[100100], tree[400400], lazy[400400];

void prop(int node, int st, int en) {
    if (lazy[node]) {
        tree[node] += (en-st+1)*lazy[node];
        if (st != en) {
            lazy[node*2] += lazy[node];
            lazy[node*2+1] += lazy[node];
        }
        lazy[node] = 0;
    }
}

void update(int node, int st, int en, int le, int ri, int val) {
    prop(node, st, en);
    if (st > ri || en < le) return;
    if (le <= st && en <= ri) {
        tree[node] += (en-st+1)*val;
        if (st != en) {
            lazy[node*2] += val;
            lazy[node*2+1] += val;
        }
        return;
    }
    update(node*2, st, (st+en)/2, le, ri, val);
    update(node*2+1, (st+en)/2+1, en, le, ri, val);
    tree[node] = tree[node*2] + tree[node*2+1];
}

int solve(int node, int st, int en, int le, int ri) {
    prop(node, st, en);
    if (st > ri || en < le) return 0;
    if (le <= st && en <= ri) return tree[node];
    return solve(node*2, st, (st+en)/2, le, ri) + solve(node*2+1, (st+en)/2+1, en, le, ri);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=1; i<=n; i++) {
        update(1, 1, n, i, i, A[i]-A[i-1]);
    }
    int m; cin>>m;
    while (m--) {
        int type; cin>>type;
        if (type == 1) {
            int l, r; cin>>l>>r;
            update(1, 1, n, l, r, 1);
            if (r < n) update(1, 1, n, r+1, r+1, l-r-1);
            continue;
        }
        int x; cin>>x;
        cout<<solve(1, 1, n, 1, x)<<'\n';
    }
    return 0;
}
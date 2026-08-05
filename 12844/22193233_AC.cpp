#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int N = 5e5+1;

int tree[N*4], lazy[N*4];

void prop(int node, int st, int en) {
    if (lazy[node]) {
        if ((st-en+1) & 1) tree[node] ^= lazy[node];
        if (st != en) {
            lazy[node*2] ^= lazy[node];
            lazy[node*2+1] ^= lazy[node];
        }
        lazy[node] = 0;
    }
}

void update(int node, int st, int en, int le, int ri, int k) {
    prop(node, st, en);
    if (st > ri || en < le) return;
    if (le <= st && en <= ri) {
        if ((st-en+1) & 1) tree[node] ^= k;
        if (st != en) {
            lazy[node*2] ^= k;
            lazy[node*2+1] ^= k;
        }
        return;
    }
    update(node*2, st, (st+en)/2, le, ri, k);
    update(node*2+1, (st+en)/2+1, en, le, ri, k);
    tree[node] = tree[node*2] ^ tree[node*2+1];
}

int solve(int node, int st, int en, int le, int ri) {
    prop(node, st, en);
    if (st > ri || en < le) return 0;
    if (le <= st && en <= ri) return tree[node];
    return solve(node*2, st, (st+en)/2, le, ri) ^ solve(node*2+1, (st+en)/2+1, en, le, ri);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=0; i<n; i++) {
        int a; cin>>a;
        update(1, 0, n-1, i, i, a);
    }
    int m; cin>>m;
    while (m--) {
        int type; cin>>type;
        if (type == 1) {
            int l, r, k; cin>>l>>r>>k;
            update(1, 0, n-1, l, r, k);
            continue;
        }
        int l, r; cin>>l>>r;
        cout << solve(1, 0, n-1, l, r) << '\n';
    }
    return 0;
}
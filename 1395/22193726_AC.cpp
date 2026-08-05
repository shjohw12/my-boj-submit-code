#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int tree[100100*4];
bool lazy[100100*4];

void prop(int node, int st, int en) {
    if (lazy[node]) {
        tree[node] = en-st+1 - tree[node];
        if (st != en) {
            lazy[node*2] = !lazy[node*2];
            lazy[node*2+1] = !lazy[node*2+1];
        }
        lazy[node] = false;
    }
}

void update(int node, int st, int en, int le, int ri) {
    prop(node, st, en);
    if (en < le || st > ri) return;
    if (le <= st && en <= ri) {
        tree[node] = en-st+1 - tree[node];
        if (st != en) {
            lazy[node*2] = !lazy[node*2];
            lazy[node*2+1] = !lazy[node*2+1];
        }
        return;
    }
    update(node*2, st, (st+en)/2, le, ri);
    update(node*2+1, (st+en)/2+1, en, le, ri);
    tree[node] = tree[node*2] + tree[node*2+1];
}

int solve(int node, int st, int en, int le, int ri) {
    prop(node, st, en);
    if (en < le || st > ri) return 0;
    if (le <= st && en <= ri) return tree[node];
    return solve(node*2, st, (st+en)/2, le, ri) + solve(node*2+1, (st+en)/2+1, en, le, ri);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    while (m--) {
        int type, s, t; cin>>type>>s>>t;
        if (!type) {
            update(1, 1, n, s, t);
            continue;
        }
        cout << solve(1, 1, n, s, t) << '\n';
    }
    return 0;
}
#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int N = 5e5+1;

int tree[N*4][20];
bool lazy[N*4][20];

void prop(int node, int st, int en, int bit) {
    if (lazy[node][bit]) {
        tree[node][bit] = en-st+1 - tree[node][bit];
        if (st != en) {
            lazy[node*2][bit] = !lazy[node*2][bit];
            lazy[node*2+1][bit] = !lazy[node*2+1][bit];
        }
        lazy[node][bit] = false;
    }
}

void update(int node, int st, int en, int le, int ri, int bit) {
    prop(node, st, en, bit);
    if (st > ri || en < le) return;
    if (le <= st && en <= ri) {
        tree[node][bit] = en-st+1 - tree[node][bit];
        if (st != en) {
            lazy[node*2][bit] = !lazy[node*2][bit];
            lazy[node*2+1][bit] = !lazy[node*2+1][bit];
        }
        return;
    }
    update(node*2, st, (st+en)/2, le, ri, bit);
    update(node*2+1, (st+en)/2+1, en, le, ri, bit);
    tree[node][bit] = tree[node*2][bit] + tree[node*2+1][bit];
}

int solve(int node, int st, int en, int le, int ri, int bit) {
    prop(node, st, en, bit);
    if (st > ri || en < le) return 0;
    if (le <= st && en <= ri) return tree[node][bit];
    return solve(node*2, st, (st+en)/2, le, ri, bit) + solve(node*2+1, (st+en)/2+1, en, le, ri, bit);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=0; i<n; i++) {
        int a; cin>>a;
        for (int j=0; j<20; j++) {
            if ((1LL<<j) & a) update(1, 0, n-1, i, i, j);
        }
    }
    int m; cin>>m;
    while (m--) {
        int type; cin>>type;
        if (type == 1) {
            int l, r, k; cin>>l>>r>>k;
            for (int j=0; j<20; j++) {
                if ((1LL<<j) & k) update(1, 0, n-1, l, r, j);
            }
            continue;
        }
        int res = 0;
        int l, r; cin>>l>>r;
        for (int j=0; j<20; j++) {
            if (solve(1, 0, n-1, l, r, j) & 1) {
                res += (1LL<<j);
            }
        }
        cout << res << '\n';
    }
    return 0;
}
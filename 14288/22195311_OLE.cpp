#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

vector<int> adj[100100];
pii ett[100100];
int tree[800800], lazy[800800], cnt;

void dfs(int cur) {
    ett[cur] = {++cnt, cnt};
    for (const auto &next : adj[cur]) {
        dfs(next);
        ett[cur].se = ++cnt;
    }
}

void prop(int node, int st, int en) {
    if (lazy[node]) {
        tree[node] += lazy[node];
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
        tree[node] += val;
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
    int n, m; cin>>n>>m;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        if (i==1) continue;
        adj[a].pb(i);
    }
    dfs(1);
    bool mode = false;
    while (m--) {
        int type; cin>>type;
        if (type == 1) {
            int a,b; cin>>a>>b;
            if (!mode) update(1, 1, cnt, ett[a].fi, ett[a].se, b);
            else {
                update(1, 1, cnt, 1, ett[a].fi, b);
                update(1, 1, cnt, ett[a].se+1, cnt, b);
            }
            continue;
        }
        if (type == 3) {
            mode = !mode;
            continue;
        }
        int a; cin>>a;
        cout << solve(1, 1, cnt, ett[a].fi, ett[a].fi) << '\n';
    }
    return 0;
}
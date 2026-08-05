#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int N = 500500;

struct node {
    int val,lazy;
};

vector<int> adj[N];
int S[N];
int euler[N<<1];
pi einv[N];
int num;
node tree[N<<3];

void dfs(int cur) {
    euler[++num] = cur;
    einv[cur].x = num;
    for (auto &nxt : adj[cur]) {
        dfs(nxt);
    }
    euler[++num] = cur;
    einv[cur].y = num;
}

void init(int nidx, int st, int en) {
    if (st == en) {
        tree[nidx].val = S[euler[st]];
        return;
    }
    init(nidx<<1, st, st+en>>1);
    init(nidx<<1|1, (st+en>>1)+1, en);
    tree[nidx].val = tree[nidx<<1].val + tree[nidx<<1|1].val;
}

void prop(int nidx, int st, int en) {
    if (!tree[nidx].lazy) return;
    tree[nidx].val += (en-st+1)*tree[nidx].lazy;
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
        tree[nidx].val += (en-st+1)*val;
        if (st != en) {
            tree[nidx<<1].lazy += val;
            tree[nidx<<1|1].lazy += val;
        }
        return;
    }
    update(nidx<<1, st, st+en>>1, le, ri, val);
    update(nidx<<1|1, (st+en>>1)+1, en, le, ri, val);
    tree[nidx].val = tree[nidx<<1].val + tree[nidx<<1|1].val;
}

int sumq(int nidx, int st, int en, int le, int ri) {
    prop(nidx, st, en);
    if (st > ri || en < le || le > ri) return 0;
    if (le <= st && en <= ri) return tree[nidx].val;
    return sumq(nidx<<1, st, st+en>>1, le, ri) + sumq(nidx<<1|1, (st+en>>1)+1, en, le, ri);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,q; cin>>n>>q;
    for (int i=1; i<=n; i++) {
        cin>>S[i];
        if (i!=1) {
            int p; cin>>p;
            adj[p].pb(i);
        }
    }
    dfs(1);
    init(1, 1, num);
    while (q--) {
        char type; cin>>type;
        if (type == 'p') {
            int a,x; cin>>a>>x;
            update(1, 1, num, einv[a].x+1, einv[a].y-1, x);
        }
        else {
            int a; cin>>a;
            cout<<sumq(1, 1, num, einv[a].x, einv[a].x)<<'\n';
        }
    }
    return 0;
}
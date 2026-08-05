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

using ti = tuple<int,int,int>;

int n;

vector<ti> adj[100100];
int sub[100100], par[100100];

vector<int> chain[100100];
// 각 노드가 속한 체인의 깊이
int depth[100100];
// 각 노드의 <체인 번호, 체인 내 인덱스>
pi inv[100100];

// hld 만들면서 dfs ordering
int pre[100100];
int num;

int idx2vtx[100100];

int tree[100100<<1];

void dfs(int cur) {
    sub[cur] = 1;
    for (auto &[nxt, w, edgenum] : adj[cur]) {
        if (nxt == par[cur]) continue;
        par[nxt] = cur;
        idx2vtx[edgenum] = nxt;
        dfs(nxt);
        sub[cur] += sub[nxt];
    }
}

void hld(int cur) {

    pre[cur] = ++num;

    inv[cur].y = sz(chain[inv[cur].x]);
    chain[inv[cur].x].push_back(cur);

    int heavy = -1, hw;
    for (auto &[nxt, w,_] : adj[cur]) {
        if (nxt == par[cur]) continue;
        if (heavy == -1 || sub[nxt] > sub[heavy]) {
            heavy = nxt;
            hw = w;
        }
    }

    if (~heavy) {
        depth[heavy] = depth[cur];
        inv[heavy].x = inv[cur].x;
        // num+1 + n-1
        tree[num + n] = hw;
        hld(heavy);
    }

    for (auto &[nxt, w,_] : adj[cur]) {
        if (nxt == par[cur] || nxt == heavy) continue;
        depth[nxt] = depth[cur] + 1;
        inv[nxt].x = nxt;
        tree[num + n] = w;
        hld(nxt);
    }
}

void update(int idx, int val) {
    tree[idx+=n-1] = val;
    for (idx>>=1; idx; idx>>=1) {
        tree[idx] = max(tree[idx<<1], tree[idx<<1|1]);
    }
}

int maxq(int a, int b) {
    int ret = 0;

    while (inv[a].x != inv[b].x) {
        if (depth[a] > depth[b]) swap(a,b);
        // depth[a] < depth[b]
        for (int le=pre[inv[a].x]+n-1, ri=pre[a]+n-1; le<=ri; le>>=1, ri>>=1) {
            if (le&1) {
                ret = max(ret, tree[le++]);
            }
            if (~ri&1) {
                ret = max(ret, tree[ri--]);
            }
        }
        a = par[inv[a].x];
    }

    if (inv[a].y > inv[b].y) swap(a,b);

    // LCA 는 a

    for (int le=pre[a]+n, ri=pre[b]+n-1; le<=ri; le>>=1, ri>>=1) {
        if (le&1) {
            ret = max(ret, tree[le++]);
        }
        if (~ri&1) {
            ret = max(ret, tree[ri--]);
        }
    }

    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    cin>>n;
    for (int i=1; i<n; i++) {
        int a,b,w; cin>>a>>b>>w;
        adj[a].push_back(ti(b, w, i));
        adj[b].push_back(ti(a, w, i));
    }

    dfs(1);
    inv[1].x = 1;
    hld(1);

    for (int i=n-1; i; i--) {
        tree[i] = max(tree[i<<1], tree[i<<1|1]);
    }

    int m; cin>>m;
    while (m--) {
        int type,a,b; cin>>type>>a>>b;
        if (type == 1) {
            update(pre[idx2vtx[a]], b);
        }
        else {
            cout<<maxq(a,b)<<'\n';
        }
    }
    return 0;
}
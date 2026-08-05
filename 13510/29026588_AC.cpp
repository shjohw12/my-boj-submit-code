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

const int N = 100100;

using ti = tuple<int,int,int>;

int n;

// <상대정점, 가중치, 간선번호>
vector<ti> adj[N];
int sub[N], par[N];
// 간선번호 -> 정점번호
int e2v[N];

// hld dfs ordering
int pre[N];
int num;

vector<int> chain[N];

// 정점이 속한 체인의 깊이
int depth[N];

// 정점의 체인번호
int chain_num[N];
// 정점의 체인 내 인덱스
int chain_idx[N];

// segtree with hld
int tree[N<<1];

void dfs(int cur) {
    sub[cur] = 1;
    for (auto &[nxt, w, edgeidx] : adj[cur]) {
        if (nxt != par[cur]) {
            e2v[edgeidx] = nxt;
            par[nxt] = cur;
            dfs(nxt);
            sub[cur] += sub[nxt];
        }
    }
}

void hld(int cur) {
    // 세그트리에 pre 값 이용하여 값 넣음
    // 같은 체인이라면 pre 값이 연속적이기 때문
    pre[cur] = ++num;

    chain_idx[cur] = sz(chain[chain_num[cur]]);
    chain[chain_num[cur]].push_back(cur);

    int heavy = -1, hw;
    for (auto &[nxt, w, edgeidx] : adj[cur]) {
        if (nxt != par[cur] && (heavy == -1 || sub[heavy] < sub[nxt])) {
            heavy = nxt;
            hw = w;
        }
    }

    if (~heavy) {
        depth[heavy] = depth[cur];
        chain_num[heavy] = chain_num[cur];
        // (num + 1) + n-1
        tree[num + n] = hw;
        hld(heavy);
    }

    for (auto &[nxt, w, edgeidx] : adj[cur]) {
        if (nxt != par[cur] && nxt != heavy) {
            depth[nxt] = depth[cur] + 1;
            chain_num[nxt] = nxt;
            // (num + 1) + n-1
            tree[num + n] = w;
            hld(nxt);
        }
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

    while (chain_num[a] != chain_num[b]) {
        if (depth[a] < depth[b]) swap(a,b);

        // a의 깊이 더큼, a의 체인에서 최댓값 구하기

        // chain_num[a] : a 속한 체인의 가장 위에 있는 정점
        for (int le=pre[chain_num[a]]+n-1, ri=pre[a]+n-1; le<=ri; le>>=1, ri>>=1) {
            if (le&1) {
                ret = max(ret, tree[le++]);
            }
            if (~ri&1) {
                ret = max(ret, tree[ri--]);
            }
        }

        // 위 체인으로 이동
        a = par[chain_num[a]];
    }

    // 이제 a,b 는 같은 체인

    if (chain_idx[a] > chain_idx[b]) swap(a,b);

    // LCA는 a

    // a의 부모간선을 제외하기 때문에 (pre[a]+1) + n-1 = pre[a]+n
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
    hld(1);

    for (int i=n-1; i; i--) {
        tree[i] = max(tree[i<<1], tree[i<<1|1]);
    }


    int m; cin>>m;
    while (m--) {
        int type,a,b; cin>>type>>a>>b;
        if (type == 1) {
            update(pre[e2v[a]], b);
        }
        else {
            cout<<maxq(a,b)<<'\n';
        }
    }

    return 0;
}
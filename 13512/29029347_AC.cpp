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

int n;

vector<int> adj[N];
int sub[N], par[N];

int pre[N];
int inv[N];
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
    for (auto &nxt : adj[cur]) {
        if (nxt == par[cur]) continue;
        par[nxt] = cur;
        dfs(nxt);
        sub[cur] += sub[nxt];
    }
}


void hld(int cur) {
    pre[cur] = ++num;
    inv[num] = cur;

    chain_idx[cur] = sz(chain[chain_num[cur]]);
    chain[chain_num[cur]].push_back(cur);

    int heavy = -1;
    for (auto &nxt : adj[cur]) {
        if (nxt == par[cur]) continue;
        if (heavy == -1 || sub[heavy] < sub[nxt]) {
            heavy = nxt;
        }
    }


    if (~heavy) {
        depth[heavy] = depth[cur];
        chain_num[heavy] = chain_num[cur];
        // (num + 1) + n-1
        hld(heavy);
    }

    for (auto &nxt : adj[cur]) {
        if (nxt == par[cur] || nxt == heavy) continue;
        depth[nxt] = depth[cur] + 1;
        chain_num[nxt] = nxt;
        hld(nxt);
    }
}

void update(int idx) {
    tree[idx+=n-1] ^= 1;
    for (idx>>=1; idx; idx>>=1) {
        tree[idx] = tree[idx<<1] + tree[idx<<1|1];
    }
}

int solve(int v) {

    int ret = -1;

    while (v) {

        int here = -1;
        for (int lo=pre[chain_num[v]], hi=pre[v]; lo<=hi;) {

            int mid = lo+hi>>1;
            int sum = 0;

            for (int le=pre[chain_num[v]]+n-1, ri=mid+n-1; le<=ri; le>>=1, ri>>=1) {
                if (le&1) {
                    sum += tree[le++];
                }
                if (~ri&1) {
                    sum += tree[ri--];
                }
            }

            if (sum) {
                here = mid;
                hi = mid-1;
            }
            else {
                lo = mid+1;
            }
        }

        if (~here) {
            ret = inv[here];
        }

        v = par[chain_num[v]];
    }

    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    cin>>n;
    for (int i=1; i<n; i++) {
        int a,b; cin>>a>>b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1);
    chain_num[1] = 1;
    hld(1);

    int q; cin>>q;
    while (q--) {
        int type,a; cin>>type>>a;
        if (type == 1) {
            update(pre[a]);
        }
        else {
            cout<<solve(a)<<'\n';
        }
    }
    return 0;
}
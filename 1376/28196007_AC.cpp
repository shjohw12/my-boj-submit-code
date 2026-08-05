// #pragma GCC optimize("Ofast")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
#include<bits/stdc++.h>
// #define int ll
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

vector<int> adj[100100];
vector<int> res;

inline int lg(int x) {
    return 31 - __builtin_clz(x);
}

struct BIT {
    vector<int> tree;
    int idx,sz,cnt;
    void init(int idx) {
        this->idx = idx;
        cnt = sz = sz(adj[idx]);
        tree.resize(sz + 5);
        for (int i=1; i<=sz; i++) tree[i] = 1<<(__builtin_ctz(i));
    }

    int find(int k) {
        int sum=0, pos=0;
        for (int i=lg(sz); ~i; i--) {
            if ((pos ^ (1<<i)) < sz && sum + tree[(pos ^ (1<<i))] < k) {
                sum += tree[pos ^= (1<<i)];
            }
        }
        return adj[idx][pos];
    }

    void erase(int x) {
        int inv = lower_bound(all(adj[idx]), x) - adj[idx].begin() + 1;
        for (; inv <= sz; inv += inv&-inv) {
            tree[inv]--;
        }
        --cnt;
    }
};

BIT bit[100100];


void dfs(int cur) {
    res.pb(cur);
    for (auto &nxt : adj[cur]) {
        bit[nxt].erase(cur);
    }
    while (bit[cur].cnt) {
        int cnt = bit[cur].cnt;
        int nxt;
        if (cnt & 1) {
            nxt = bit[cur].find((cnt+1)>>1);
        }
        else {
            nxt = bit[cur].find(1);
        }
        dfs(nxt);
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,m; cin>>n>>m;
    vector<pi> edge;
    edge.reserve(m);
    while (m--) {
        int a,b; cin>>a>>b;
        if (a == b) continue;
        if (a > b) swap(a, b);
        edge.pb(pi(a, b));
    }
    sort(all(edge));
    edge.erase(unique(all(edge)), edge.end());
    for (auto &[a,b] : edge) {
        adj[a].pb(b); adj[b].pb(a);
    }
    for (int i=1; i<=n; i++) bit[i].init(i);
    dfs(1);
    for (auto &i : res) cout<<i<<' ';
    cout<<'\n';

    return 0;
}
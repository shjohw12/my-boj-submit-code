#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

int n, cnt = 0;
vector <int> adj[nmax];
bitset<nmax> visited;
int tree[nmax*4];
ll level[nmax];
pii loc[nmax];

void dfs(int node, int lev) {
    visited[node] = true;
    level[node] = lev;
    int left = cnt, right = cnt;
    cnt++;
    for (int next : adj[node]) {
        if (!visited[next]) {
            dfs(next, lev+1);
            right = cnt;
            cnt++;
        }
    }
    loc[node] = {left, right};
}

void update(int i) {
    for (i += 2*n-1; i > 0; i >>= 1) {
        tree[i]++;
    }
}

ll solve(int left, int right) {
    ll ret = 0;
    for (left += 2*n-1, right += 2*n-1; left <= right; left >>= 1, right >>= 1) {
        if (left & 1) ret += tree[left++];
        if (!(right & 1)) ret += tree[right--];
    }
    return ret;
}

int main() {
    int root, m;
    scanf("%d%d", &n,&root);
    for (int i = 1; i < n; i++) {
        int a, b;
        scanf("%d%d", &a,&b);
        adj[a].pb(b), adj[b].pb(a);
    }
    dfs(root, 1);
    scanf("%d", &m);
    while (m--) {
        int a, b;
        scanf("%d%d", &a,&b);
        if (a < 2) update(loc[b].fi);
        else printf("%lld\n", solve(loc[b].fi, loc[b].se) * level[b]);
    }
    return 0;
}
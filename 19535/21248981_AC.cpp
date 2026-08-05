#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 3e5+5;

vector <int> adj[N], tree[N];
bitset<N> visited;
ll dp[N][4];
ll D, G;

void dfs(int vtx) {
    visited[vtx] = true;
    for (int next : adj[vtx]) {
        if (!visited[next]) {
            tree[vtx].pb(next);
            dfs(next);
        }
    }
}

ll count(int vtx, int lev) {
    if (dp[vtx][lev] >= 0) return dp[vtx][lev];
    if (!lev) return dp[vtx][lev] = 1;
    ll ret = 0;
    for (int next : tree[vtx]) {
        ret += count(next, lev-1);
    }
    return dp[vtx][lev] = ret;
}

void solve(int vtx) {
    ll c3 = count(vtx, 3), c2 = count(vtx, 2), c1 = count(vtx, 1);
    D += c3;
    for (int next : tree[vtx]) {
        ll tmp = count(next, 1);
        G += tmp*(tmp-1)/2;
        if (c2 - tmp > 0) D += c2 - tmp;
    }
    G += c1*(c1-1)*(c1-2)/6;
    for (int next : tree[vtx]) solve(next);
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i=1; i<n; i++) {
        int a,b;
        scanf("%d%d", &a,&b);
        adj[a].pb(b);
        adj[b].pb(a);
    }
    dfs(1);
    memset(dp, -1, sizeof(dp));
    solve(1);
    if (D == 3*G) {
        printf("DUDUDUNGA");
        return 0;
    }
    if (D > 3*G) {
        printf("D");
        return 0;
    }
    printf("G");
    return 0;
}
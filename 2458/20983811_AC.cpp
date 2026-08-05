#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 505;

vector <int> adj[N], rev[N];
bitset<N> visited;
int cnt;

void dfs(int vtx, bool org) {
    visited[vtx] = true;
    cnt++;
    if (org) {
        for (int next : adj[vtx]) {
            if (!visited[next]) dfs(next, org);
        }
    }
    else {
        for (int next : rev[vtx]) {
            if (!visited[next]) dfs(next, org);
        }
    }
}

int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    while (m--) {
        int a,b;
        scanf("%d%d", &a,&b);
        adj[a].pb(b);
        rev[b].pb(a);
    }
    int res = 0;
    for (int i=1; i<=n; i++) {
        cnt = 0;
        visited.reset();
        dfs(i, true);
        visited.reset();
        dfs(i, false);
        if (cnt == n+1) res++;
    }
    printf("%d\n", res);
    return 0;
}
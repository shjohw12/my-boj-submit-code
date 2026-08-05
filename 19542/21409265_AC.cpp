#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

int n,s,d;
vector <int> adj[N];
bitset<N> visited;
int sublev[N];
int res = -2;

int f(int vtx) {
    visited[vtx] = true;
    int ret = 0;
    for (int next : adj[vtx]) {
        if (!visited[next]) ret = max(ret, f(next)+1);
    }
    return sublev[vtx] = ret;
}

void dfs(int vtx) {
    visited[vtx] = false;
    if (sublev[vtx] < d) return;
    res += 2;
    if (sublev[vtx] == d) return;
    for (int next : adj[vtx]) {
        if (visited[next]) dfs(next);
    }
}

int main() {
    scanf("%d%d%d",&n,&s,&d);
    for (int i=1; i<n; i++) {
        int a,b;
        scanf("%d%d",&a,&b);
        adj[a].pb(b);
        adj[b].pb(a);
    }
    f(s);
    dfs(s);
    printf("%d\n", max(res, 0));
    return 0;
}
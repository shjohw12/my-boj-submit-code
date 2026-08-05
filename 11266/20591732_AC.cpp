#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e4+5;
const int inf = 1e9;

vector <int> adj[nmax];

int pre[nmax], low[nmax];
int cnt = 0;

set <int> res;

void f(int vtx, int p) {
    int child = 0;
    bool flag = false;
    pre[vtx] = cnt++;

    for (int next : adj[vtx]) {
        if (vtx == p) continue;

        // tree edge
        if (pre[next] == -1) {
            child++;
            f(next, vtx);
            low[vtx] = min(low[vtx], low[next]);

            if (pre[vtx] <= low[next]) flag = true;
        }
        // back edge
        else low[vtx] = min(low[vtx], pre[next]);
    }

    if (p == -1 && child > 1) res.insert(vtx);
    if (p > -1 && flag) res.insert(vtx);
}

int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    while (m--) {
        int a, b;
        scanf("%d%d", &a,&b);
        adj[a].pb(b);
        adj[b].pb(a);
    }
    for (int i = 1; i <= n; i++) {
        pre[i] = -1;
        low[i] = inf;
    }
    for (int i = 1; i <= n; i++) {
        if (pre[i] == -1) f(i, -1);
    }
    printf("%d\n", res.size());
    for (int a : res) printf("%d ", a);
    return 0;
}
#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e5+5;
const int inf = 1e9;

vector <int> adj[nmax];

int pre[nmax], low[nmax];
int cnt = 0;

set <pii> res;

void f(int vtx, int p) {
    low[vtx] = pre[vtx] = cnt++;

    for (int next : adj[vtx]) {
        if (next == p) continue;

        // tree edge
        if (pre[next] == -1) {
            f(next, vtx);
            low[vtx] = min(low[vtx], low[next]);

            if (pre[vtx] < low[next]) {
                res.insert({min(vtx, next), max(vtx, next)});
            }
        }
        // back edge
        else low[vtx] = min(low[vtx], pre[next]);
    }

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
    memset(pre, -1, sizeof(pre));
    f(1, -1);
    printf("%d\n", res.size());
    for (pii p : res) printf("%d %d\n", p.fi, p.se);
    return 0;
}
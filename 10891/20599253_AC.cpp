#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e5+5;

vector <int> adj[nmax];
vector <pii> bcc[nmax];
int cnt = 1, bcnt = 1;
int visit[nmax];
stack <pii> s;

int dfs(int vtx, int p) {
    int ret = visit[vtx] = cnt++;

    for (int next : adj[vtx]) {
        if (p == next) continue;

        if (visit[next] < visit[vtx]) s.push({vtx, next});

        if (visit[next] > 0) ret = min(ret, visit[next]);
        else {
            int sub = dfs(next, vtx);
            ret = min(ret, sub);
            if (visit[vtx] <= sub) {
                if (s.top() != make_pair(vtx, next)) {
                    while (s.top() != make_pair(vtx, next)) {
                        bcc[bcnt].pb(s.top());
                        s.pop();
                    }
                    bcc[bcnt++].pb(s.top());
                    s.pop();
                }
                else s.pop();
            }
        }
    }

    return ret;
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
    for (int i = 1; i <= n; i++) if (!visit[i]) dfs(i, -1);
    vector <int> spr(n+1, false);
    for (int i = 1; i < bcnt; i++) {
        vector <int> edge(n+1, 0);
        vector <int> tmp;
        for (pii p : bcc[i]) {
            if (spr[p.fi] || spr[p.se] || (++edge[p.fi] > 2) || (++edge[p.se] > 2)) {
                printf("Not cactus");
                return 0;
            }
            tmp.pb(p.fi);
            tmp.pb(p.se);
        }
        for (int a : tmp) spr[a] = true;
    }
    printf("Cactus");
    return 0;
}
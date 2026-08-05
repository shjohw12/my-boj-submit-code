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
stack <pii> s;
int visit[nmax], level[nmax];
int cnt;
bool res[nmax];

int f(int vtx, int p, int lev) {
    int ret = visit[vtx] = cnt++;
    level[vtx] = lev;

    for (int next : adj[vtx]) {
        if (next == p) continue;

        if (visit[vtx] > visit[next]) s.push({vtx, next});

        if (visit[next] > 0) ret = min(ret, visit[next]);
        else {
            int sub = f(next, vtx, lev+1);
            ret = min(ret, sub);
            if (visit[vtx] <= sub) {
                set <int> bcc;
                bool lucky = false;
                while (!s.empty() && (s.top() != make_pair(vtx, next))) {
                    if (!((abs(level[s.top().fi] - level[s.top().se])) & 1)) {
                        lucky = true;
                    }
                    bcc.insert(s.top().fi);
                    bcc.insert(s.top().se);
                    s.pop();
                }
                bcc.insert(s.top().fi);
                bcc.insert(s.top().se);
                s.pop();
                if (lucky) {
                    for (int a : bcc) res[a] = true;
                }
            }
        }
    }

    return ret;
}

int main() {
    int TC;
    scanf("%d", &TC);
    for (int tc = 1; tc <= TC; tc++) {
        int n, m;
        scanf("%d%d", &n,&m);
        for (int i = 1; i <= n; i++) {
            adj[i].clear();
            visit[i] = -1;
            res[i] = false;
        }
        while (!s.empty()) s.pop();
        cnt = 1;
        while (m--) {
            int a, b;
            scanf("%d%d", &a,&b);
            adj[a].pb(b);
            adj[b].pb(a);
        }
        for (int i = 1; i <= n; i++) if (visit[i] < 0) f(i, -1, 1);
        int ans = 0;
        for (int i = 1; i <= n; i++) if (res[i]) ans++;
        printf("%d\n", ans);
    }
    return 0;
}
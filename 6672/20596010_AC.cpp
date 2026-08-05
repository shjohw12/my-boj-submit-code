#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e4+5;

vector <int> adj[nmax];
int visit[nmax];
int spr[nmax];
int cnt, Max;

int f(int vtx, int p) {
    int ret = visit[vtx] = cnt++;
    int child = 0, flag = 0;

    for (int next : adj[vtx]) {
        if (next == p) continue;

        if (visit[next] == -1) {
            child++;
            int sub = f(next, vtx);
            ret = min(ret, sub);
            if (sub >= visit[vtx]) flag++;
        }
        else ret = min(ret, visit[next]);
    }

    if (p == -1 && child > 1) spr[vtx] += child - 1;
    else if (p > -1 && flag) spr[vtx] += flag;
    Max = max(Max, spr[vtx]);

    return ret;
}


int main() {
    while (1) {
        int n, m;
        scanf("%d%d", &n,&m);
        if (!n) break;
        if (m == 0) {
            printf("%d\n", n-1);
            continue;
        }
        for (int i = 0; i < n; i++) {
            adj[i].clear();
            visit[i] = -1;
            spr[i] = 0;
        }
        cnt = 1, Max = 0;
        while (m--) {
            int a, b;
            scanf("%d%d", &a,&b);
            adj[a].pb(b);
            adj[b].pb(a);
        }
        int cc = 0;
        for (int i = 0; i < n; i++) {
            if (visit[i] == -1) {
                cc++;
                f(i, -1);
            }
        }
        printf("%d\n", cc + Max);
    }
    return 0;
}
#include <bits/stdc++.h>
using namespace std;

#define MAXN 100005
#define pb push_back
#define sz(v) ((int)(v).size())
typedef long long lld;

int N, M;
int up[MAXN], H[MAXN], P[MAXN], last[MAXN];
bool is_cut[MAXN], V[MAXN];
vector <int> con[MAXN], tcon[MAXN];

void dfs(int n)
{
    up[n] = H[n];
    for (int t : con[n]) {
        if (H[t] && t != P[n]) {
            up[n] = min(up[n], H[t]);
        }
        else if (!H[t]) {
            H[t] = H[n] + 1; P[t] = n;
            tcon[n].pb(t);
            dfs(t);
            if (up[t] >= H[n]) is_cut[n] = 1;
            up[n] = min(up[n], up[t]);
        }
    }
}

void ff(int n, int &size, int &conn, int id)
{
    V[n] = 1; size++;
    for (int t : con[n]) {
        if (is_cut[t]) {
            if (last[t] != id) conn++;
            last[t] = id;
            continue;
        }
        if (V[t]) continue;
        ff(t, size, conn, id);
    }
}

int main()
{
    int ts = 0;
    while (scanf("%d", &M) && M) {
        printf("Case %d: ", ++ts);
        N = 0;
        for (int i = 1; i <= M; i++) {
            int a, b;
            scanf("%d%d", &a, &b);
            con[a].pb(b); con[b].pb(a);
            N = max(N, a); N = max(N, b);
        }
        for (int i = 1; i <= N; i++) {
            tcon[i].clear();
            H[i] = P[i] = is_cut[i] = V[i] = 0;
            last[i] = 0;
        }
        H[1] = P[1] = 1; dfs(1);
        is_cut[1] = sz(tcon[1]) > 1;
        int ans = 0; lld cnt = 1;
        for (int i = 1; i <= N; i++) if (!is_cut[i] && !V[i]) {
            int size = 0, conn = 0;
            ff(i, size, conn, i);
            if (conn == 1) ans++, cnt *= size;
        }
        if (ans) printf("%d %lld\n", ans, cnt);
        else printf("2 %lld\n", (lld)N * (N - 1) / 2);
        for (int i = 1; i <= N; i++) con[i].clear();
    }
}

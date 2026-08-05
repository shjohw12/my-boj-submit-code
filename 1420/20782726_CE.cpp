#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <char, char> pcc;
const int nmax = 102;

char A[nmax][nmax];
vector <pcc> adj[nmax][nmax];
char cap[nmax][nmax][nmax][nmax], flow[nmax][nmax][nmax][nmax];
int main() {
    int n, m;
    scanf("%d %d", &n,&m);
    for (int i = 1; i <= n; i++) {
        getchar();
        for (int j = 1; j <= m; j++) {
            char c = getchar();
            if (c == 'K') A[i][j] = 2;
            else if (c == 'H') A[i][j] = 3;
            else if (c == '.') A[i][j] = 1;
        }
    }
    pcc sc, sk;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (!A[i][j]) continue;
            if (A[i][j] == 2) sc = {i,j};
            else if (A[i][j] == 3) sk = {i, j};
            string s1 = "0211", s2 = "1102";
            for (int k = 0; k < 4; k++) {
                char a = A[i+s1[k]-'1'][j+s2[k]-'1'];
                if (A[i][j]==2 && a==3) {
                    printf("-1");
                    return 0;
                }
                if (!a || a==2) continue;
                else {
                    cap[i][j][i+s1[k]-'1'][j+s2[k]-'1'] = 1;
                    adj[i][j].pb({i+s1[k]-'1', j+s2[k]-'1'});
                }
            }
        }
    }
    int res = 0;
    while (1) {
        pcc prev[nmax][nmax];
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) prev[i][j] = {-1, -1};
        }
        queue <pcc> q;
        q.push(sc);
        while (!q.empty() && prev[sk.fi][sk.se] == make_pair(-1, -1)) {
            pcc cur = q.front();
            q.pop();
            for (pcc next : adj[cur.fi][cur.se]) {
                if (cap[cur.fi][cur.se][next.fi][next.se] - flow[cur.fi][cur.se][next.fi][next.se] > 0
                && prev[next.fi][next.se] == make_pair(-1, -1)) {
                    q.push({next.fi, next.se});
                    prev[next.fi][next.se] = {cur.fi, cur.se};
                    if (next == sk) break;
                }
            }
        }
        if (prev[sk.fi][sk.se] == make_pair(-1, -1)) break;
        for (pcc p = sk; p != sc; p = prev[p.fi][p.se]) {
            flow[prev[p.fi][p.se].fi][prev[p.fi][p.se].se][p.fi][p.se] += 1;
            flow[p.fi][p.se][prev[p.fi][p.se].fi][prev[p.fi][p.se].se] -= 1;
        }
        res += 1;
    }
    printf("%d\n", res);
    return 0;
}
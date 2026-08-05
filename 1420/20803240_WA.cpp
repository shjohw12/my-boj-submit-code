#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e4+5;

int A[105][105];
vector <int> adj[nmax];
bitset<nmax*nmax> cap;
char flow[nmax][nmax];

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
    int sc, sk;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int a = A[i][j];
            if (!a) continue;
            int cur = (i-1)*m + j;
            if (a == 2) sc = cur;
            else if (a == 3) sk = cur;
            string s1 = "0211", s2 = "1102";
            for (int k = 0; k < 4; k++) {
                int ii = i+s1[k]-'1', jj = j+s2[k]-'1';
                int b = A[ii][jj];
                if (a==2 && b==3) {
                    printf("-1");
                    return 0;
                }
                if (!b || b==2) continue;
                int next = (ii-1)*m+jj;
                cap[cur*nmax+next] = true;
                adj[cur].pb(next);
                adj[next].pb(cur);
            }
        }
    }
    int res = 0;
    while (1) {
        int prev[nmax];
        memset(prev, -1, sizeof(prev));
        queue <int> q;
        q.push(sc);
        while (!q.empty() && prev[sk] == -1) {
            int cur = q.front();
            q.pop();
            for (int next : adj[cur]) {
                if (((cap[cur*nmax+next] ? 1 : 0) - flow[cur][next] > 0) && (prev[next] == -1)) {
                    q.push(next);
                    prev[next] = cur;
                    if (next == sk) break;
                }
            }
        }
        if (prev[sk] == -1) break;
        for (int i = sk; i != sc; i = prev[i]) {
            flow[prev[i]][i] += 1;
            flow[i][prev[i]] -= 1;
        }
        res += 1;
    }
    printf("%d\n", res);
    return 0;
}
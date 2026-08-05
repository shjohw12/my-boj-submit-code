#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e4+5;
const int inf = 1e9;

bool A[105][105];
vector <int> adj[nmax];
map <pii, int> cp;
map <pii, int> fl;
int main() {
    int n, m;
    scanf("%d %d", &n,&m);
    pii sc, sk;
    for (int i = 0; i < n; i++) {
        getchar();
        for (int j = 0; j < m; j++) {
            char c = getchar();
            if (c=='#') continue;
            A[i][j] = true;
            if (c=='K') sc = {i,j};
            else if (c=='H') sk = {i,j};
            int a = i*m+j;
            cp[{a*2, a*2+1}] = 1;
            adj[a*2].pb(a*2+1);
            cp[{a*2+1, a*2}] = 0;
            adj[a*2+1].pb(a*2);
        }
    }

    if (abs(sc.fi-sk.fi)+abs(sc.se-sk.se)==1) {
        printf("-1\n");
        return 0;
    }

    int from = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (!A[i][j]) {
                from += 2;
                continue;
            }
            if (j < m-1 && A[i][j+1]) {
                int to = from+2;
                cp[{from+1, to}] = inf;
                cp[{to, from+1}] = 0;
                adj[to].pb(from+1);
                adj[from+1].pb(to);

                cp[{to+1, from}] = inf;
                cp[{from, to+1}] = 0;
                adj[to+1].pb(from);
                adj[from].pb(to+1);
            }
            if (i < n-1 && A[i+1][j]) {
                int to = from+2*m;
                cp[{from+1, to}] = inf;
                cp[{to, from+1}] = 0;
                adj[to].pb(from+1);
                adj[from+1].pb(to);

                cp[{to+1, from}] = inf;
                cp[{from, to+1}] = 0;
                adj[to+1].pb(from);
                adj[from].pb(to+1);
            }
            from += 2;
        }
    }
    int scn = sc.fi*m+sc.se, skn = sk.fi*m+sk.se, res = 0;
    scn = scn*2+1, skn *= 2;
    while (1) {
        int prev[nmax];
        memset(prev, -1, sizeof(prev));

        queue <int> q;
        q.push(scn);

        while (!q.empty()) {
            int cur = q.front();
            q.pop();
            for (int next : adj[cur]) {
                if ((prev[next] < 0) && (cp[{cur, next}] - fl[{cur, next}] > 0)) {
                    q.push(next);
                    prev[next] = cur;
                    if (next == skn) break;
                }
            }
        }

        if (prev[skn] == -1) break;

        for (int i = skn; i != scn; i = prev[i]) {
            fl[{prev[i], i}] += 1;
            fl[{i, prev[i]}] -= 1;
        }
        res++;
    }
    printf("%d\n", res);

    return 0;
}
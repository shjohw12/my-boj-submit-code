#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 505;
const int inf = 5e6+5;

vector <pii> adj[nmax];
ll dist[nmax];
bool inq[nmax];
queue <int> q;
int cnt[nmax];

int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    while (m--) {
        int a, b, c;
        scanf("%d%d%d", &a,&b,&c);
        adj[a].pb({c, b});
    }
    for (int i = 2; i <= n; i++) dist[i] = inf;
    inq[1] = true;
    cnt[1] = 1;
    q.push(1);

    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        inq[cur] = false;

        for (pii next : adj[cur]) {
            if (dist[cur] + next.fi < dist[next.se]) {
                dist[next.se] = dist[cur] + next.fi;
                if (!inq[next.se]) {
                    cnt[next.se]++;
                    if (cnt[next.se] >= n) {
                        printf("-1");
                        return 0;
                    }
                    inq[next.se] = true;
                    q.push(next.se);
                }
            }
        }
    }

    for (int i = 2; i <= n; i++) {
        printf("%lld\n", (dist[i] == inf) ? -1 : dist[i]);
    }

    return 0;
}
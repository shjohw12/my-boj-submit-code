#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

bool middle[105];
vector <pii> adj[105];
int cnt[105][105], in[105];
queue <int> q;
int main() {
    int n,m; scanf("%d%d", &n,&m);
    while (m--) {
        int a,b,c; scanf("%d%d%d",&a,&b,&c);
        adj[b].pb({a,c});
        middle[a] = true;
        in[a]++;
    }
    for (int i=1; i<n; i++) {
        if (!in[i]) {
            cnt[i][i] = 1;
            q.push(i);
        }
    }
    while (q.size()) {
        int cur = q.front(); q.pop();
        for (pii next : adj[cur]) {
            for (int i=1; i<n; i++) {
                cnt[next.fi][i] += cnt[cur][i]*next.se;
            }
            if (--in[next.fi] == 0) q.push(next.fi);
        }
    }
    for (int i=1; i<n; i++) {
        if (!middle[i]) printf("%d %d\n", i, cnt[n][i]);
    }
    return 0;
}
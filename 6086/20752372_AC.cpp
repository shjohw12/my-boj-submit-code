#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

vector <int> adj[55];
int cap[55][55], flow[55][55];
int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        char a,b;
        int c;
        scanf(" %c %c %d", &a,&b,&c);
        a = a <= 'Z' ? a - 'A' : a - 'a' + 26;
        b = b <= 'Z' ? b - 'A' : b - 'a' + 26;
        adj[a].pb(b);
        adj[b].pb(a);
        cap[a][b] = cap[b][a] += c;
    }
    int res = 0;
    while (1) {
        int prev[55];
        memset(prev, -1, sizeof(prev));
        queue <int> q;
        q.push(0);
        while (!q.empty() && prev[25] == -1) {
            int cur = q.front();
            q.pop();
            for (int next : adj[cur]) {
                if (cap[cur][next] - flow[cur][next] > 0 && prev[next] == -1) {
                    q.push(next);
                    prev[next] = cur;
                    if (next == 25) break;
                }
            }
        }
        if (prev[25] == -1) break;
        int fl = 987654321;
        for (int i = 25; i > 0; i = prev[i]) {
            fl = min(fl, cap[prev[i]][i] - flow[prev[i]][i]);
        }
        for (int i = 25; i > 0; i = prev[i]) {
            flow[prev[i]][i] += fl;
            flow[i][prev[i]] -= fl;
        }
        res += fl;
    }
    printf("%d", res);
    return 0;
}
#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

vector <int> adj[N];
queue <int> q;
int rumor[N];
int res[N];
int main() {
    int n;
    scanf("%d", &n);
    for (int i=1; i<=n; i++) {
        while (1) {
            int a;
            scanf("%d", &a);
            adj[i].pb(a);
            if (!a) break;
        }
    }
    int m;
    scanf("%d", &m);
    memset(res, -1, sizeof(int)*(n+5));
    while (m--) {
        int a;
        scanf("%d", &a);
        q.push(a);
        res[a] = 0;
    }
    while (q.size()) {
        int cur = q.front();
        q.pop();
        for (int next : adj[cur]) {
            if (res[next] >= 0) continue;
            if (++rumor[next] >= (adj[next].size()/2)) {
                res[next] = res[cur] + 1;
                q.push(next);
            }
        }
    }
    for (int i=1; i<=n; i++) printf("%d ", res[i]);
    return 0;
}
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
int res[105];

void f(int vtx, int cnt) {
    if (!middle[vtx]) {
        res[vtx] += cnt;
        return;
    }
    for (pii next : adj[vtx]) {
        f(next.fi, cnt*next.se);
    }
}


int main() {
    int n,m; scanf("%d%d", &n,&m);
    while (m--) {
        int a,b,c; scanf("%d%d%d",&a,&b,&c);
        middle[a] = true;
        adj[a].pb({b, c});
    }
    f(n, 1);
    for (int i=1; i<n; i++) {
        if (!middle[i]) printf("%d %d\n", i, res[i]);
    }
    return 0;
}
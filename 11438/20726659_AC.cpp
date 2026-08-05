#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e5+5;

int n;
vector <int> adj[nmax];
bitset<nmax> visited;
pii sparse[nmax*2][20];
int loc[nmax], lg2[nmax*2], cnt = 0;

void dfs(int node, int lev) {
    visited[node] = true;
    sparse[cnt][0] = {lev, node};
    loc[node] = cnt++;
    for (int next : adj[node]) {
        if (!visited[next]) {
            dfs(next, lev+1);
            sparse[cnt++][0] = {lev, node};
        }
    }
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i < n; i++) {
        int a, b;
        scanf("%d%d", &a,&b);
        adj[a].pb(b), adj[b].pb(a);
    }
    dfs(1, 1);
    int pw2[20];
    pw2[0] = 1;
    for (int i = 1; i < 20; i++) {
        pw2[i] = pw2[i-1]*2;
        if (pw2[i] <= 2*n-1) lg2[pw2[i]] = i;
        for (int j = 0; j < 2*n-1; j++) {
            if (j+pw2[i-1] >= 2*n-1) continue;
            sparse[j][i] = (sparse[j][i-1].fi < sparse[j+pw2[i-1]][i-1].fi) ?
            sparse[j][i-1] : sparse[j+pw2[i-1]][i-1];
        }
    }
    int cur = lg2[2];
    for (int i = 3; i <= 2*n-1; i++) {
        if (!lg2[i]) lg2[i] = cur;
        else cur = lg2[i];
    }
    int m;
    scanf("%d", &m);
    while (m--) {
        int a, b;
        scanf("%d%d", &a,&b);
        int left = min(loc[a], loc[b]), right = max(loc[a], loc[b]);
        int len = right - left + 1;
        int x = lg2[len];
        printf("%d\n", (sparse[left][x] < sparse[left+len-pw2[x]][x]) ?
        sparse[left][x].se : sparse[left+len-pw2[x]][x].se);
    }
    return 0;
}
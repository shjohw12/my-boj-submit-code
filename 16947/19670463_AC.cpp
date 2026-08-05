#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define Swap(x, y, Type) { \
    Type Tmp = (x); \
    (x) = (y); \
    (y) = Tmp; \
}
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 3e3+1;
const int inf = 1e9;

vector <int> G[nsize];
int S[nsize];
bool cycle[nsize];
bool visited[nsize];

int Find(int a) {
    if (S[a] == a) return a;
    return S[a] = Find(S[a]);
}

bool Union(int a, int b) {
    a = Find(a), b = Find(b);
    if (a == b) return true;
    S[a] = b;
    return false;
}

int dfs(int vtx, int d) {
    if (cycle[vtx]) return d;
    visited[vtx] = true;
    int ret = inf;
    for (int chd : G[vtx]) {
        if (!visited[chd]) ret = min(ret, dfs(chd, d+1));
    }
    visited[vtx] = false;
    return ret;
}

bool dfs2(int cur, int dest) {
    if (cur == dest) return cycle[cur] = true;
    visited[cur] = true;
    for (int chd : G[cur]) {
        if (!visited[chd]) {
            if (dfs2(chd, dest)) return cycle[cur] = true;
        }
    }
    return false;
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) S[i] = i;
    for (int i = 0; i < n; i++) {
        int a, b;
        scanf(" %d %d", &a, &b);
        G[a].pb(b);
        G[b].pb(a);
        if (Union(a, b)) {
            memset(visited + 1, false, sizeof(bool) * n);
            dfs2(a, b);
        }
    }
    memset(visited + 1, false, sizeof(bool) * n);
    for (int i = 1; i <= n; i++) {
        printf("%d ", dfs(i, 0));
    }
    return 0;
}
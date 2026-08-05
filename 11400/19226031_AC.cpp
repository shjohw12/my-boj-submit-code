#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define Swap(x, y, type) { \
    type Tmp = (x); \
    (x) = (y); \
    (y) = Tmp; \
}
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
const int Size = 1e5+1;

vector <int> vtx[Size];
int visited[Size];
int visit = 0;
set <pii> cut;

int dfs(int idx, int par) {
    int res = visited[idx] = ++visit;
    for (int adj : vtx[idx]) {
        if (adj == par) continue;
        if (visited[adj]) res = min(res, visited[adj]);
        else {
            int chdMin = dfs(adj, idx);
            if (chdMin > visited[idx]) cut.insert(mp(min(idx, adj), max(idx, adj)));
            res = min(res, chdMin);
        }
    }
    return res;
}


int main() {
    int v, e;
    scanf("%d %d", &v, &e);
    while (e--) {
        int a, b;
        scanf(" %d %d", &a, &b);
        vtx[a].pb(b);
        vtx[b].pb(a);
    }
    for (int i = 1; i <= v; i++) {
        if (!visited[i]) dfs(i, true);
    }
    printf("%d\n", cut.size());
    for (pii iter : cut) {
        printf("%d %d\n", iter.first, iter.second);
    }
    return 0;
}
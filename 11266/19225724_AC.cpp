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
const int Size = 1e4+1;

vector <int> vtx[Size];
int visited[Size];
int visit = 0;
bool cut[Size];
int cutNum = 0;

int dfs(int idx, bool root) {
    int res = visited[idx] = ++visit;
    int chd = 0;
    for (int adj : vtx[idx]) {
        if (visited[adj]) res = min(res, visited[adj]);
        else {
            chd++;
            int chdMin = dfs(adj, false);
            if (!root && chdMin >= visited[idx]) {
                if (!cut[idx]) {
                    cut[idx] = true;
                    cutNum++;
                }
            }
            res = min(res, chdMin);
        }
    }
    if (root && chd > 1) {
        if (!cut[idx]) {
            cut[idx] = true;
            cutNum++;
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
    printf("%d\n", cutNum);
    for (int i = 1; i <= v; i++) {
        if (cut[i]) printf("%d ", i);
    }
    return 0;
}
#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 1e6+5;

vector <int> tree[nsize];
vector <int> dir[nsize];
bool visited[nsize];
int dp[nsize][2];

void dfs(int node) {
    visited[node] = true;
    for (int chd : tree[node]) {
        if (!visited[chd]) {
            dir[node].pb(chd);
            dfs(chd);
        }
    }
}

int dfs2(int node, bool ear) {
    if (dp[node][ear]) return dp[node][ear];
    int ret = ear ? 1 : 0;
    for (int chd : dir[node]) {
        if (ear) {
            ret += min(dfs2(chd, true), dfs2(chd, false));
        }
        else {
            ret += dfs2(chd, true);
        }
    }
    return dp[node][ear] = ret;
}

int main() {
    int n;
    scanf("%d", &n);
    while (--n) {
        int u, v;
        scanf(" %d %d", &u, &v);
        tree[u].pb(v);
        tree[v].pb(u);
    }
    dfs(1);
    printf("%d", min(dfs2(1, true), dfs2(1, false)));
    return 0;
}
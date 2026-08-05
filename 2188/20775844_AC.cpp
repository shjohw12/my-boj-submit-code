#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

vector <int> adj[205];
int A[205], B[205];
bitset<205> visited;

bool dfs(int vtx) {
    visited[vtx] = true;
    for (int next : adj[vtx]) {
        if (!B[next] || (!visited[B[next]] && dfs(B[next]))) {
            A[vtx] = next;
            B[next] = vtx;
            return true;
        }
    }
    return false;
}

int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    for (int i = 1; i <= n; i++) {
        int t;
        scanf("%d", &t);
        while (t--) {
            int a;
            scanf("%d", &a);
            adj[i].pb(a);
        }
    }
    int res = 0;
    for (int i = 1; i <= n; i++) {
        if (!A[i]) {
            visited.reset();
            if (dfs(i)) res++;
        }
    }
    printf("%d\n", res);
    return 0;
}
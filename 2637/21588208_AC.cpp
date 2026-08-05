#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

typedef struct sarr {
    int A[105];
} arr;

bool middle[105], visited[105];
vector <pii> adj[105];
int n, dp[105][105];

arr f(int vtx, int cnt) {
    arr ret;
    memset(ret.A, 0, sizeof(ret.A));
    if (visited[vtx]) {
        for (int i=1; i<n; i++) ret.A[i] = dp[vtx][i]*cnt;
        return ret;
    }
    if (!middle[vtx]) {
        ret.A[vtx] = cnt;
        return ret;
    }
    for (pii next : adj[vtx]) {
        arr tmp = f(next.fi, next.se*cnt);
        for (int i=1; i<n; i++) ret.A[i] += tmp.A[i];
    }
    visited[vtx] = true;
    for (int i=1; i<n; i++) dp[vtx][i] = ret.A[i] / cnt;
    return ret;
}

int main() {
    int m; scanf("%d%d", &n,&m);
    while (m--) {
        int a,b,c; scanf("%d%d%d",&a,&b,&c);
        middle[a] = true;
        adj[a].pb({b, c});
    }
    f(n, 1);
    for (int i=1; i<n; i++) {
        if (!middle[i]) printf("%d %d\n", i, dp[n][i]);
    }
    return 0;
}
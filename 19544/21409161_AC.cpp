#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 505;
const ll R = 1e9+7;

vector <int> adj[N], rev[N], post, scc[N];
bitset<N> visited;
bool edge[N][N];
int scc_cnt, scc_num[N];
ll fact[N];

void dfs(int vtx) {
    visited[vtx] = true;
    for (int next : rev[vtx]) {
        if (!visited[next]) dfs(next);
    }
    post.pb(vtx);
}

void Find(int vtx) {
    visited[vtx] = false;
    scc[scc_cnt].pb(vtx);
    scc_num[vtx] = scc_cnt;
    for (int next : adj[vtx]) {
        if (visited[next]) Find(next);
    }
}

int main() {
    int n;
    scanf("%d", &n);
    fact[0] = 1;
    for (int i=1; i<=n; i++) fact[i] = fact[i-1]*i%R;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            int a;
            scanf("%d", &a);
            if (i==j || a==0) continue;
            adj[i].pb(j);
            rev[j].pb(i);
            edge[i][j] = true;
        }
    }
    for (int i=1; i<=n; i++) {
        if (!visited[i]) dfs(i);
    }
    for (int i=post.size()-1; i>=0; i--) {
        if (visited[post[i]]) {
            scc_cnt++;
            Find(post[i]);
        }
    }
    ll res = 1;
    for (int i=1; i<=scc_cnt; i++) {
        if (scc[i].size() > 1) continue;
        int vtx = scc[i][0];
        ll curnum = 0, curcnt = 1;
        for (int i=1; i<=n; i++) {
            if (edge[vtx][i]) {
                if (scc_num[i] > curnum) {
                    curnum = scc_num[i];
                    curcnt = scc[scc_num[i]].size();
                }
            }
        }
        res = res*curcnt%R;
    }
    int cnt = 0;
    for (int i=1; i<=scc_cnt; i++) {
        if (scc[i].size() >= 3) {
            res = res*fact[scc[i].size()-1]%R;
        }
    }
    printf("%lld\n", res);
    return 0;
}
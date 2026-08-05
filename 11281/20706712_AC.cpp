#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e4+5;
const int bias = 1e4;

vector <int> adj[nmax], rev[nmax];
bitset<nmax> visited;
stack <int> s;
vector <int> scc[nmax];
int scc_num[nmax];
int scc_cnt = 1;

void dfs(int vtx) {
    visited[vtx] = true;
    for (int next : rev[vtx]) {
        if (!visited[next]) dfs(next);
    }
    s.push(vtx);
}

void make_scc(int vtx) {
    if ((vtx > bias && scc_num[vtx-(vtx-bias)*2] == scc_cnt) ||
    (vtx < bias && scc_num[vtx+(bias-vtx)*2] == scc_cnt)) {
        printf("0");
        exit(0);
    }
    visited[vtx] = false;
    scc[scc_cnt].pb(vtx);
    scc_num[vtx] = scc_cnt;
    for (int next : adj[vtx]) {
        if (visited[next]) make_scc(next);
    }
}

int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    while (m--) {
        int a, b;
        scanf("%d%d", &a,&b);
        adj[-a+bias].pb(b+bias);
        rev[b+bias].pb(-a+bias);
        adj[-b+bias].pb(a+bias);
        rev[a+bias].pb(-b+bias);
    }
    visited[bias] = true;
    for (int i = -n+bias; i <= n+bias; i++) {
        if (!visited[i]) dfs(i);
    }
    while (!s.empty()) {
        int cur = s.top();
        s.pop();
        if (!visited[cur]) continue;
        make_scc(cur);
        scc_cnt++;
    }
    for (int i = scc_cnt-1; i >= 1; i--) {
        for (int vtx : scc[i]) {
            if (vtx > bias) {
                if (!visited[vtx-(vtx-bias)*2]) {
                    visited[vtx] = true;
                }
            }
            else {
                if (!visited[vtx+(bias-vtx)*2]) {
                    visited[vtx] = true;
                }
            }
        }
    }
    printf("1\n");
    for (int i = 1; i <= n; i++) {
        printf("%d ", visited[i+bias] ? 0 : 1);
    }
    return 0;
}
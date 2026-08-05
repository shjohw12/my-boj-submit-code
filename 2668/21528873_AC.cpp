#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

vector <int> adj[105], rev[105];
bool visited[105];
stack <int> s;
vector <int> scc[105], res;
int scc_num = 0;

void dfs(int vtx) {
    visited[vtx] = true;
    for (int next : rev[vtx]) {
        if (!visited[next]) dfs(next);
    }
    s.push(vtx);
}

void Find(int vtx) {
    visited[vtx] = false;
    scc[scc_num].pb(vtx);
    for (int next : adj[vtx]) {
        if (visited[next]) Find(next);
    }
}

int main() {
    int n; scanf("%d",&n);
    for (int i=1; i<=n; i++) {
        int a; scanf("%d", &a);
        adj[i].pb(a);
        rev[a].pb(i);
    }
    for (int i=1; i<=n; i++) {
        if (!visited[i]) dfs(i);
    }
    while (s.size()) {
        if (visited[s.top()]) {
            scc_num++;
            Find(s.top());
        }
        s.pop();
    }
    for (int i=1; i<=scc_num; i++) {
        if (scc[i].size() == 1) {
            if (adj[scc[i][0]][0] == scc[i][0]) res.pb(scc[i][0]);
        }
        else {
            for (int a : scc[i]) res.pb(a);
        }
    }
    sort(res.begin(), res.end());
    printf("%d\n", res.size());
    for (int a : res) printf("%d ", a);
    return 0;
}
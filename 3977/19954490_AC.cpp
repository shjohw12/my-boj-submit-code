#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 1e5+5;

int scccnt;
stack <int> s;
vector <int> g[nsize];
vector <int> revg[nsize];
bool visited[nsize];
vector <int> scc[nsize];
vector <int> sccg[nsize];
int sccnum[nsize];
int in[nsize];

void dfs(int vtx) {
    visited[vtx] = true;
    for (int c : g[vtx]) {
        if (!visited[c]) dfs(c);
    }
    s.push(vtx);
}

void Find(int vtx) {
    visited[vtx] = true;
    sccnum[vtx] = scccnt;
    scc[scccnt].pb(vtx);
    for (int c : revg[vtx]) {
        if (!visited[c]) Find(c);
    }
}

void sccdfs(int vtx) {
    visited[vtx] = true;
    for (int c : sccg[vtx]) {
        if (!visited[c]) sccdfs(c);
    }
}

int main() {
    int TC;
    scanf("%d", &TC);
    for (int T = 1; T <= TC; T++) {
        int n, m;
        scanf("%d%d", &n,&m);
        while (!s.empty()) s.pop();
        for (int i = 0; i < n; i++) {
            g[i].clear();
            revg[i].clear();
            scc[i].clear();
            sccg[i].clear();
            visited[i] = false;
            sccnum[i] = 0;
            in[i] = 0;
        }
        scccnt = 0;
        while (m--) {
            int a, b;
            scanf("%d%d", &a,&b);
            g[a].pb(b);
            revg[b].pb(a);
        }
        for (int i = 0; i < n; i++) {
            if (!visited[i]) dfs(i);
        }
        memset(visited, false, sizeof(bool)*n);
        while (!s.empty()) {
            if (!visited[s.top()]) {
                Find(s.top());
                scccnt++;
            }
            s.pop();
        }
        for (int i = 0; i < n; i++) {
            for (int c : g[i]) {
                if (sccnum[i] != sccnum[c]) {
                    in[sccnum[c]]++;
                    sccg[sccnum[i]].pb(sccnum[c]);
                }
            }
        }
        vector <int> res;
        bool confused = false;
        for (int i = 0; i < scccnt; i++) {
            if (in[i] == 0) {
                if (confused) {
                    confused = false;
                    break;
                }
                confused = true;
                for (int vtx : scc[i]) res.pb(vtx);
            }
        }
        if (!confused) {
            printf("Confused\n");
        }
        else {
            sort(res.begin(), res.end());
            for (int a : res) printf("%d\n", a);
        }
        printf("\n");
    }
    return 0;
}
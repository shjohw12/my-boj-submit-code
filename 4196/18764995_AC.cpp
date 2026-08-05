#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
typedef pair <int, int> pii;

vector <int> G[100001];
vector <int> R[100001];
stack <int> s;
bool visited[100001];
int sccIdx[100001];
vector <int> scc;
int sccNum;
pii P[100001];
int in[100001];
vector <int> SG[100001];

void dfs(int vtx) {
    if (visited[vtx]) return;
    visited[vtx] = true;
    vector <int> v = G[vtx];
    vector <int>::iterator iter;
    for (iter = v.begin(); iter != v.end(); iter++) dfs(*iter);
    s.push(vtx);
}

void rdfs(int vtx) {
    if (visited[vtx]) return;
    visited[vtx] = true;
    scc.pb(vtx);
    vector <int> v = R[vtx];
    vector <int>::iterator iter;
    for (iter = v.begin(); iter != v.end(); iter++) rdfs(*iter);
}

int main() {
    int TC;
    scanf("%d", &TC);
    while (TC--) {
        for (int i = 1; i <= 100000; i++) {
            G[i].clear();
            R[i].clear();
            visited[i] = false;
            sccIdx[i] = 0;
            P[i] = mp(0, 0);
            in[i] = 0;
            SG[i].clear();
        }
        while (!s.empty()) s.pop();
        scc.clear();
        sccNum = 0;
        int n, m;
        scanf(" %d %d", &n, &m);
        for (int i = 1; i <= m; i++)  {
            int x, y;
            scanf(" %d %d", &x, &y);
            P[i] = mp(x, y);
            G[x].pb(y);
            R[y].pb(x);
        }
        for (int i = 1; i <= n; i++) dfs(i);
        memset(visited, false, sizeof(visited));
        while (!s.empty()) {
            scc.clear();
            rdfs(s.top());
            s.pop();
            if (scc.size()) {
                sccNum++;
                vector <int>::iterator iter;
                for (iter = scc.begin(); iter != scc.end(); iter++) sccIdx[*iter] = sccNum;
            }
        }
        for (int i = 1; i <= m; i++) {
            pii p = P[i];
            int s1 = sccIdx[p.first], s2 = sccIdx[p.second];
            SG[s1].pb(s2);
            if (s1 != s2) in[s2]++;
        }
        int res = 0;
        for (int i = 1; i <= sccNum; i++) {
            if (in[i] == 0) res++;
        }
        printf("%d\n", res);
    }
    return 0;
}
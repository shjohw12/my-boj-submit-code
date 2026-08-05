#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
typedef pair <int, int> pii;

vector <int> G[10001];
vector <int> R[10001];
stack <int> s;
bool visited[10001];
vector <int> scc[10001];
vector <int> tmp;
int sccNum = 0;
pii p[10001];

bool cmp(const pii &p1, const pii &p2) {
    return p1.first < p2.first;
}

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
    tmp.pb(vtx);
    vector <int> v = R[vtx];
    vector <int>::iterator iter;
    for (iter = v.begin(); iter != v.end(); iter++) rdfs(*iter);
}

int main() {
    int v, e;
    scanf("%d %d", &v, &e);
    while (e--) {
        int a, b;
        scanf(" %d %d", &a, &b);
        G[a].pb(b);
        R[b].pb(a);
    }
    for (int i = 1; i <= v; i++) dfs(i);
    memset(visited, false, sizeof(visited));
    while (!s.empty()) {
        tmp.clear();
        rdfs(s.top());
        s.pop();
        if (tmp.size()) {
            sort(tmp.begin(), tmp.end());
            scc[++sccNum] = tmp;
        }
    }
    for (int i = 1; i <= sccNum; i++) p[i] = mp(scc[i][0], i);
    sort(p + 1, p + sccNum + 1, cmp);
    printf("%d\n", sccNum);
    for (int i = 1; i <= sccNum; i++) {
        int sccIdx = p[i].second;
        vector <int> v = scc[sccIdx];
        vector <int>::iterator iter;
        for (iter = v.begin(); iter != v.end(); iter++) printf("%d ", *iter);
        printf("-1\n");
    }
    return 0;
}
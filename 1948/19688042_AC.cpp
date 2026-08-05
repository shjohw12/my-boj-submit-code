#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define Swap(x, y, Type) { \
    Type Tmp = (x); \
    (x) = (y); \
    (y) = Tmp; \
}
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <int, pii> piii;
const int nsize = 1e4+1;
const int msize = 1e5+1;

vector <piii> G[nsize];
vector <pii> revG[nsize];
int revdist[nsize];
priority_queue < pii, vector <pii>, less <pii> > pq;
int start, dest;
int maxdist;
bool res[msize];

void dfs(int vtx, int d) {
    for (piii cp : G[vtx]) {
        if ((d + cp.first + revdist[cp.second.first] >= maxdist) &&
        (!res[cp.second.second])) {
            res[cp.second.second] = true;
            dfs(cp.second.first, d + cp.first);
        }
    }
}


int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= m; i++) {
        int a, b, c;
        scanf(" %d %d %d", &a, &b, &c);
        G[a].pb({c, {b, i}});
        revG[b].pb({c, a});
    }
    scanf(" %d %d", &start, &dest);
    pq.push({0, dest});
    while (!pq.empty()) {
        pii p = pq.top();
        pq.pop();
        if (p.first >= revdist[p.second]) {
            for (pii cp : revG[p.second]) {
                if (p.first + cp.first > revdist[cp.second]) {
                    revdist[cp.second] = p.first + cp.first;
                    pq.push({p.first + cp.first, cp.second});
                }
            }
        }
    }
    maxdist = revdist[start];
    dfs(start, 0);
    int rescnt = 0;
    for (int i = 1; i <= m; i++) {
        if (res[i]) rescnt++;
    }
    printf("%d\n%d", maxdist, rescnt);
    return 0;
}
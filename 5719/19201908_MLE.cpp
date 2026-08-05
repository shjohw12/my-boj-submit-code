#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define Abs(x) ( ((x) < 0) ? (-(x)) : (x) )
#define Min(x, y) ( ((x) < (y)) ? (x) : (y) )
#define Max(x, y) ( ((x) > (y)) ? (x) : (y) )
#define Swap(x, y, type) { \
    type Tmp = (x); \
    (x) = (y); \
    (y) = Tmp; \
}
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <int, ll> pil;
typedef pair <ll, int> pli;
typedef pair <pii, int> piii;
const int Size = 5e2;
const int EdgeSize = 1e4;

vector <piii> Graph[Size];
vector <piii> revGraph[Size];
priority_queue < pii, vector <pii>, greater <pii> > pq;
queue <piii> q;
unsigned destDist[Size];
bool removedEdge[EdgeSize];
int main() {
    while (1) {
        int n, m, s, d;
        scanf("%d %d", &n, &m);
        if (n == 0) break;
        scanf(" %d %d", &s, &d);
        for (int i = 0; i < Size; i++) {
            Graph[i].clear();
            revGraph[i].clear();
            destDist[i] = -1;
        }
        memset(removedEdge, false, sizeof(removedEdge));
        for (int i = 0; i < m; i++) {
            int u, v, p;
            scanf(" %d %d %d", &u, &v, &p);
            Graph[u].pb(mp(mp(p, v), i));
            revGraph[v].pb(mp(mp(p, u), i));
        }
        pq.push(mp(0, d));
        while (!pq.empty()) {
            pii p = pq.top();
            pq.pop();
            if (p.first <= destDist[p.second]) {
                destDist[p.second] = p.first;
                for (piii adji : revGraph[p.second]) {
                    pii adj = adji.first;
                    if (p.first + adj.first < destDist[adj.second]) {
                        pq.push(mp(destDist[adj.second] = p.first + adj.first, adj.second));
                    }
                }
            }
        }
        int shortest = destDist[s];
        if (shortest == -1) {
            printf("-1\n");
            continue;
        }
        for (piii adj : Graph[s]) {
            q.push(adj);
        }
        while (!q.empty()) {
            piii pi = q.front();
            q.pop();
            pii p = pi.first;
            if (p.first + destDist[p.second] == shortest) {
                removedEdge[pi.second] = true;
                for (piii adji : Graph[p.second]) {
                    pii adj = adji.first;
                    q.push(mp(mp(p.first + adj.first, adj.second), adji.second));
                }
            }
        }
        pq.push(mp(0, d));
        memset(destDist, -1, sizeof(destDist));
        while (!pq.empty()) {
            pii p = pq.top();
            pq.pop();
            if (p.first <= destDist[p.second]) {
                destDist[p.second] = p.first;
                for (piii adji : revGraph[p.second]) {
                    if (removedEdge[adji.second]) continue;
                    pii adj = adji.first;
                    if (p.first + adj.first < destDist[adj.second]) {
                        pq.push(mp(destDist[adj.second] = p.first + adj.first, adj.second));
                    }
                }
            }
        }
        printf("%d\n", destDist[s]);
        getchar();
    }
    return 0;
}
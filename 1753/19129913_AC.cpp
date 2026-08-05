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
const int Size = 2e4+1;

vector <pii> G[Size];
unsigned dist[Size];
priority_queue < pii, vector <pii>, greater <pii> > pq;
int main() {
    int n, e;
    scanf("%d %d", &n, &e);
    int start;
    scanf(" %d", &start);
    while (e--) {
        int u, v, w;
        scanf(" %d %d %d", &u, &v, &w);
        G[u].pb(mp(v, w));
    }
    memset(dist, -1, sizeof(dist));
    pq.push(mp(0, start));
    while (!pq.empty()) {
        pii p = pq.top();
        pq.pop();
        if (p.first <= dist[p.second]) {
            int curDist = dist[p.second] = p.first;
            vector <pii> pv = G[p.second];
            vector <pii>::iterator iter;
            for (iter = pv.begin(); iter != pv.end(); iter++) {
                pii p = *iter;
                if (curDist + p.second < dist[p.first]) {
                    dist[p.first] = curDist + p.second;
                    pq.push(mp(curDist + p.second, p.first));
                }
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        if (dist[i] == -1) printf("INF\n");
        else printf("%d\n", dist[i]);
    }
    return 0;
}
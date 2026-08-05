#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define Swap(x, y, type) { \
    type Tmp = (x); \
    (x) = (y); \
    (y) = Tmp; \
}
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
const int Size = 1e3+1;

vector <pii> graph[Size];
priority_queue < pii, vector <pii>, greater <pii> > pq;
vector <int> res[Size];
int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);
    while (m--) {
        int a, b, c;
        scanf(" %d %d %d", &a, &b, &c);
        graph[a].pb(mp(c, b));
    }
    pq.push(mp(0, 1));
    while (!pq.empty()) {
        pii p = pq.top();
        pq.pop();
        res[p.second].pb(p.first);
        for (pii adj : graph[p.second]) {
            int s = res[adj.second].size();
            if (s < k) {
                pq.push(mp(p.first + adj.first, adj.second));
            }
            else if (res[adj.second][s-1] > p.first + adj.first) {
                res[adj.second].pop_back();
                pq.push(mp(p.first + adj.first, adj.second));
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        if (res[i].size() >= k) printf("%d\n", res[i][k-1]);
        else printf("-1\n");
    }
    return 0;
}
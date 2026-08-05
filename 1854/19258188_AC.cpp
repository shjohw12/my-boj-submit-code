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
priority_queue < int, vector <int>, less <int> > res[Size];
int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);
    while (m--) {
        int a, b, c;
        scanf(" %d %d %d", &a, &b, &c);
        graph[a].pb(mp(c, b));
    }
    pq.push(mp(0, 1));
    res[1].push(0);
    while (!pq.empty()) {
        pii p = pq.top();
        pq.pop();
        for (pii adj : graph[p.second]) {
            if (res[adj.second].size() < k) {
                res[adj.second].push(p.first + adj.first);
                pq.push(mp(p.first + adj.first, adj.second));
            }
            else if (res[adj.second].top() > p.first + adj.first) {
                res[adj.second].pop();
                res[adj.second].push(p.first + adj.first);
                pq.push(mp(p.first + adj.first, adj.second));
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        if (res[i].size() == k) printf("%d\n", res[i].top());
        else printf("-1\n");
    }
    return 0;
}
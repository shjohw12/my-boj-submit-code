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
set <int> S[Size];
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
        for (pii adj : graph[p.second]) {
            if (S[adj.second].size() < k &&
            (S[adj.second].find(p.first + adj.first) == S[adj.second].end())) {
                S[adj.second].insert(p.first + adj.first);
                pq.push(mp(p.first + adj.first, adj.second));
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        if (S[i].size() == k) {
            set <int>::iterator iter = S[i].end();
            iter--;
            printf("%d\n", *iter);
        }
        else printf("-1\n");
    }
    return 0;
}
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
const int nsize = 1e5+1;
const int inf = 1e9+1;

vector <pii> G[nsize];
int limit[nsize];
priority_queue < pii, vector <pii>, less <pii> > pq;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    while (m--) {
        int a, b, c;
        scanf(" %d %d %d", &a, &b, &c);
        G[a].pb({c, b});
        G[b].pb({c, a});
    }
    int start, dest;
    scanf(" %d %d", &start, &dest);
    limit[start] = inf;
    pq.push({inf, start});
    while (!pq.empty()) {
        pii p = pq.top();
        pq.pop();
        if (limit[p.second] <= p.first) {
            for (pii cp : G[p.second]) {
                if (min(p.first, cp.first) > limit[cp.second]) {
                    limit[cp.second] = min(p.first, cp.first);
                    pq.push({min(p.first, cp.first), cp.second});
                }
            }
        }
    }
    printf("%d", limit[dest]);
    return 0;
}
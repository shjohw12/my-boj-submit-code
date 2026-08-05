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
typedef pair <int, pii> piii;
const int VtxSize = 1e4+1;
const int EdgeSize = 1e5+1;

int VtxSet[VtxSize];
piii Edge[EdgeSize];

int Find(int a) {
    if (VtxSet[a] == a) return a;
    return VtxSet[a] = Find(VtxSet[a]);
}

void Union(int a, int b) {
    a = Find(a); b = Find(b);
    if (a != b) VtxSet[a] = b;
}

int main() {
    int v, e;
    scanf("%d %d", &v, &e);
    for (int i = 0; i < e; i++) {
        int a, b, c;
        scanf(" %d %d %d", &a, &b, &c);
        Edge[i] = mp(c, mp(a, b));
    }
    sort(Edge, Edge + e);
    for (int i = 1; i <= v; i++) VtxSet[i] = i;
    int EdgeIdx = 0;
    ll res = 0;
    for (int i = 1; i < v; i++) {
        while (1) {
            piii pi = Edge[EdgeIdx++];
            if (Find(pi.second.first) != Find(pi.second.second)) {
                res += pi.first;
                Union(pi.second.first, pi.second.second);
                break;
            }
        }
    }
    printf("%lld", res);
    return 0;
}
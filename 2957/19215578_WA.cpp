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
const int Size = 3e5+1;
typedef pair <int, pii> piii;

piii Tree[Size*4];
int Idx[Size];

void init(int node, int start, int end) {
    if (start == end) Idx[start] = node;
    else {
        int half = (start + end) / 2;
        init(node * 2, start, half);
        init(node * 2 + 1, half + 1, end);
    }
}

void update(int node, int start, int end, int left, int right, int lev, int wall) {
    if (right < start || left > end) return;
    if (left <= start && end <= right) {
        Tree[node].first = lev;
        if (wall > 0) Tree[node].second.second = wall;
        else Tree[node].second.first = -wall;
        return;
    }
    int half = (start + end) / 2;
    update(node * 2, start, half, left, right, lev, wall);
    update(node * 2 + 1, half + 1, end, left, right, lev, wall);
}

piii bottomup(int node) {
    if (Tree[node].first > 0) return Tree[node];
    return bottomup(node / 2);
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < Size * 4; i++) Tree[i] = mp(0, mp(0, n + 1));
    init(1, 1, n);
    int node;
    scanf(" %d", &node);
    if (node > 1) update(1, 1, n, 1, node - 1, 1, node);
    if (node < n) update(1, 1, n, node + 1, n, 1, -node); // leftwall
    printf("0\n");
    ll res = 0;
    for (int i = 1; i < n; i++) {
        scanf(" %d", &node);
        piii p = bottomup(Idx[node]);
        res += (p.first++);
        printf("%lld\n", res);
        if (node > 1) update(1, 1, n, p.second.first + 1, node - 1, p.first, node);
        if (node < n) update(1, 1, n, node + 1, p.second.second - 1, p.first, -node);
    }
    return 0;
}
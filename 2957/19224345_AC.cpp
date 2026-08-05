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
pii TreeRange[Size*4];
int Idx[Size];
int n;

void init(int node, int start, int end) {
    TreeRange[node] = mp(start, end);
    if (start == end) Idx[start] = node;
    else {
        int half = (start + end) / 2;
        init(node * 2, start, half);
        init(node * 2 + 1, half + 1, end);
    }
}

void update(int node, int start, int end, int left, int right, int lev, int wall) {
    if (left > right) return;
    if (right < start || left > end) return;
    if (left <= start && end <= right) {
        if (lev > 0) Tree[node].first = lev;
        if (wall > 0) Tree[node].second.second = wall;
        else Tree[node].second.first = -wall;
        return;
    }
    int half = (start + end) / 2;
    update(node * 2, start, half, left, right, lev, wall);
    update(node * 2 + 1, half + 1, end, left, right, lev, wall);
}

piii bottomup(int node, int idx) {
    if (Tree[node].first > 0) {
        pii p = TreeRange[node];
        piii pi = Tree[node];
        update(1, 1, n, p.first, idx - 1, 0, -pi.second.first);
        update(1, 1, n, idx + 1, p.second, 0, pi.second.second);
        return pi;
    }
    return bottomup(node / 2, idx);
}

int main() {
    scanf("%d", &n);
    for (int i = 0; i < Size * 4; i++) Tree[i] = mp(0, mp(0, n + 1));
    init(1, 1, n);
    int idx;
    scanf(" %d", &idx);
    if (idx > 1) update(1, 1, n, 1, idx - 1, 1, idx);
    if (idx < n) update(1, 1, n, idx + 1, n, 1, -idx);
    printf("0\n");
    ll res = 0;
    for (int i = 1; i < n; i++) {
        scanf(" %d", &idx);
        piii p = bottomup(Idx[idx], idx);
        res += (p.first++);
        printf("%lld\n", res);
        if (idx > 1) update(1, 1, n, p.second.first + 1, idx - 1, p.first, idx);
        if (idx < n) update(1, 1, n, idx + 1, p.second.second - 1, p.first, -idx);
    }
    return 0;
}
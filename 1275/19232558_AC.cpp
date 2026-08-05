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
const int Size = 1e5+1;

ll Tree[Size*4];
ll A[Size];

ll init(int node, int start, int end) {
    if (start == end) return Tree[node] = A[start];
    return Tree[node] = init(node * 2, start, (start + end) / 2) +
    init(node * 2 + 1, (start + end) / 2 + 1, end);
}

ll solve(int node, int start, int end, int left, int right) {
    if (left > end || right < start) return 0;
    if (left <= start && end <= right) return Tree[node];
    return solve(node * 2, start, (start + end) / 2, left, right) +
    solve(node * 2 + 1, (start + end) / 2 + 1, end, left, right);
}

void update(int node, int start, int end, int idx, ll val) {
    Tree[node] += val;
    if (start == end) return;
    int half = (start + end) / 2;
    if (idx <= half) update(node * 2, start, half, idx, val);
    else update(node * 2 + 1, half + 1, end, idx, val);
}

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    for (int i = 1; i <= n; i++) scanf(" %lld", A+i);
    init(1, 1, n);
    while (q--) {
        int x, y, a, b;
        scanf(" %d %d %d %d", &x, &y, &a, &b);
        if (x > y) Swap(x, y, int);
        printf("%lld\n", solve(1, 1, n, x, y));
        update(1, 1, n, a, b - A[a]);
        A[a] = b;
    }
    return 0;
}
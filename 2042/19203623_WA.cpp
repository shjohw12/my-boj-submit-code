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
typedef unsigned long long ull;
typedef pair <int, int> pii;
const int Size = 1e6+1;

ll Tree[Size*4];
ll A[Size];

ll init(int node, int start, int end) {
    if (start == end) return Tree[node] = A[start];
    int half = (start + end) / 2;
    return Tree[node] = init(node * 2, start, half) +
    init(node * 2 + 1, half + 1, end);
}

ll sum(int node, int start, int end, int left, int right) {
    if (right < start || end < left) return 0;
    if (left <= start && end <= right) return Tree[node];
    int half = (start + end) / 2;
    return sum(node * 2, start, half, left, right) +
    sum(node * 2 + 1, half + 1, end, left, right);
}

void update(int node, int start, int end, int idx, ll val) {
    Tree[node] += val;
    if (start == end) return;
    int half = (start + end) / 2;
    if (idx <= half) update(node * 2, start, half, idx, val);
    else update(node * 2 + 1, half + 1, end, idx, val);
}

int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);
    for (int i = 1; i <= n; i++) scanf(" %lld", A+i);
    init(1, 1, n);
    m += k;
    while (m--) {
        int a, b;
        scanf(" %d %d", &a, &b);
        if (a < 2) {
            ll c;
            scanf(" %lld", &c);
            ll val = c - A[b];
            update(1, 1, n, b, val);
        }
        else {
            int c;
            scanf(" %d", &c);
            printf("%lld\n", sum(1, 1, n, b, c));
        }
    }
    return 0;
}
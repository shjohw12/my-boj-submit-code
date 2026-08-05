#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define Swap(x, y, Type) { \
    Type Tmp = (x); \
    (x) = (y); \
    (y) = Tmp; \
}
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
const int nsize = 1e6+1;

ll A[nsize];
ll tree[nsize*4];

ll init(int node, int start, int end) {
    if (start == end) return tree[node] = A[start];
    return tree[node] = init(node*2, start, (start+end)/2) +
    init(node*2+1, (start+end)/2+1, end);
}

void update(int node, int start, int end, int idx, int val) {
    if (start <= idx && idx <= end) tree[node] += val;
    if (start == end) return;
    if (idx <= (start + end) / 2) update(node*2, start, (start+end)/2, idx, val);
    else update(node*2+1, (start+end)/2+1, end, idx, val);
}

ll query(int node, int start, int end, int left, int right) {
    if (end < left || start > right) return 0;
    if (left <= start && end <= right) return tree[node];
    return query(node*2, start, (start+end)/2, left, right) +
    query(node*2+1, (start+end)/2+1, end, left, right);
}


int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);
    for (int i = 1; i <= n; i++) {
        scanf(" %lld", A+i);
    }
    init(1, 1, n);
    m += k;
    while (m--) {
        int a, b;
        scanf(" %d %d", &a, &b);
        if (a < 2) {
            ll c;
            scanf(" %lld", &c);
            update(1, 1, n, b, c - A[b]);
            A[b] = c;
        }
        else {
            int c;
            scanf(" %d", &c);
            printf("%lld\n", query(1, 1, n, b, c));
        }
    }
    return 0;
}
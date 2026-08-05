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
typedef pair <ll, ll> pll;
const int nsize = 1e6+1;

ll A[nsize];
pll tree[nsize*4];

ll init(int node, int start, int end) {
    if (start == end) return tree[node].first = A[start];
    return tree[node].first = init(node*2, start, (start+end)/2) +
    init(node*2+1, (start+end)/2+1, end);
}

void update(int node, int start, int end, int left, int right, int val) {
    if (tree[node].second != 0) {
        tree[node].first += (end - start + 1) * tree[node].second;
        if (start < end) {
            tree[node*2].second += tree[node].second;
            tree[node*2+1].second += tree[node].second;
        }
        tree[node].second = 0;
    }
    if (right < start || left > end) return;
    if (left <= start && end <= right) {
        tree[node].first += (end - start + 1) * val;
        if (start < end) {
            tree[node*2].second += val;
            tree[node*2+1].second += val;
        }
        return;
    }
    update(node*2, start, (start+end)/2, left, right, val);
    update(node*2+1, (start+end)/2+1, end, left, right, val);
    tree[node].first = tree[node*2].first + tree[node*2+1].first;
}

ll query(int node, int start, int end, int left, int right) {
    if (tree[node].second != 0) {
        tree[node].first += (end - start + 1) * tree[node].second;
        if (start < end) {
            tree[node*2].second += tree[node].second;
            tree[node*2+1].second += tree[node].second;
        }
        tree[node].second = 0;
    }
    if (right < start || left > end) return 0;
    if (left <= start && end <= right) return tree[node].first;
    return query(node*2, start, (start+end)/2, left, right) +
    query(node*2+1, (start+end)/2+1, end, left, right);
}

int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);
    for (int i = 1; i <= n; i++) {
        scanf(" %lld", A+i);
    }
    init(1,1,n);
    m += k;
    while (m--) {
        int a;
        scanf(" %d", &a);
        if (a < 2) {
            int b, c; ll d;
            scanf(" %d %d %lld", &b, &c, &d);
            update(1, 1, n, b, c, d);
        }
        else {
            int b, c;
            scanf(" %d %d", &b, &c);
            printf("%lld\n", query(1, 1, n, b, c));
        }
    }
    return 0;
}
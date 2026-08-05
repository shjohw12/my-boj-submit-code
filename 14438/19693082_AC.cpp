#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 1e5+5;
const int inf = 1e9+5;

int A[nsize];
int tree[nsize*4];

int init(int node, int start, int end) {
    if (start == end) return tree[node] = A[start];
    return tree[node] = min(init(node*2, start, (start+end)/2),
    init(node*2+1, (start+end)/2+1, end));
}

int update(int node, int start, int end, int idx, int val) {
    if (idx < start || idx > end) return tree[node];
    if (start == end) return tree[node] = val;
    return tree[node] = min(update(node*2, start, (start + end)/2,
    idx, val), update(node*2+1, (start+end)/2+1, end, idx, val));
}

int query(int node, int start, int end, int left, int right) {
    if (right < start || left > end) return inf;
    if (left <= start && end <= right) return tree[node];
    return min(query(node*2, start, (start+end)/2, left, right),
    query(node*2+1, (start+end)/2+1, end, left, right));
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf(" %d", A+i);
    }
    init(1, 1, n);
    int m;
    scanf(" %d", &m);
    while (m--) {
        int a, b, c;
        scanf(" %d %d %d", &a, &b, &c);
        if (a < 2) update(1, 1, n, b, c);
        else printf("%d\n", query(1, 1, n, b, c));
    }
    return 0;
}
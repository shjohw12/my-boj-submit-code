#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 1e5+5;
const int inf = 1e9+5;

int n;
int idx[nsize*2];
int tree[nsize*8];

int init(int node, int start, int end) {
    if (start == end) {
        return tree[node] = (start >= n+1) ? 1 : 0;
    }
    return tree[node] = init(node*2, start, (start+end)/2) +
    init(node*2+1, (start+end)/2+1, end);
}

int query(int node, int start, int end, int left, int right) {
    if (start > right || left > end || left > right) return 0;
    if (left <= start && end <= right) return tree[node];
    return query(node*2, start, (start+end)/2, left, right) +
    query(node*2+1, (start+end)/2+1, end, left, right);
}

void update(int node, int start, int end, int idx, bool add) {
    tree[node] = tree[node] + (add ? 1 : -1);
    if (start == end) return;
    if (idx <= (start+end)/2) update(node*2, start, (start+end)/2, idx, add);
    else update(node*2+1, (start+end)/2+1, end, idx, add);
}

int main() {
    int TC;
    scanf("%d", &TC);
    while (TC--) {
        int m;
        scanf(" %d %d", &n, &m);
        for (int i = 1; i <= n; i++) idx[i] = n+i;
        init(1, 1, 2*n);
        for (int i = n; i > n-m; i--) {
            int a;
            scanf(" %d", &a);
            printf("%d ", query(1, 1, 2*n, i+1, idx[a]-1));
            update(1, 1, 2*n, idx[a], false);
            update(1, 1, 2*n, idx[a] = i, true);
        }
        printf("\n");
    }
    return 0;
}
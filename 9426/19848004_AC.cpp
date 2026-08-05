#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 25e4+5;
const int msize = 65536;

int A[msize];
int tree[msize*4];
int B[nsize];

int init(int node, int start, int end) {
    if (start == end) return tree[node] = A[start];
    return tree[node] = init(node*2, start, (start+end)/2) +
    init(node*2+1, (start+end)/2+1, end);
}

int query(int node, int start, int end, int ord) {
    if (start == end) return start;
    if (tree[node*2] >= ord) return query(node*2, start, (start+end)/2, ord);
    return query(node*2+1, (start+end)/2+1, end, ord - tree[node*2]);
}

void update(int node, int start, int end, int idx, int val) {
    tree[node] += val;
    if (start == end) return;
    if (idx <= (start+end)/2) update(node*2, start, (start+end)/2, idx, val);
    else update(node*2+1, (start+end)/2+1, end, idx, val);
}

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    for (int i = 0; i < k; i++) {
        int a;
        scanf(" %d", &a);
        A[a]++;
        B[i] = a;
    }
    init(1, 0, msize-1);
    ll res = 0;
    res += query(1, 0, msize-1, (k+1)/2);
    for (int i = k; i < n; i++) {
        int a;
        scanf(" %d", &a);
        B[i] = a;
        update(1, 0, msize-1, B[i-k], -1);
        update(1, 0, msize-1, a, 1);
        res += query(1, 0, msize-1, (k+1)/2);
    }
    printf("%lld", res);
    return 0;
}
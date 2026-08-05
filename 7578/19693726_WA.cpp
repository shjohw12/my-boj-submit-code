#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 5e5+5;
const int idxsize = 1e6+5;
const int inf = 1e9+5;

int Aidx[idxsize];
int tree[nsize*4];

int init(int node, int start, int end) {
    if (start == end) return tree[node] = 1;
    return tree[node] = init(node*2, start, (start+end)/2) +
    init(node*2+1, (start+end)/2+1, end);
}

void update(int node, int start, int end, int idx) {
    tree[node]--;
    if (start == end) return;
    if (idx <= (start+end)/2) update(node*2, start, (start+end)/2, idx);
    else update(node*2+1, (start+end)/2+1, end, idx);
}

int query(int node, int start, int end, int left, int right) {
    if (end < left || start > right || left > right) return 0;
    if (left <= start && end <= right) return tree[node];
    return query(node*2, start, (start+end)/2, left, right) +
    query(node*2+1, (start+end)/2+1, end, left, right);
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        int a;
        scanf(" %d", &a);
        Aidx[a] = i;
    }
    init(1, 1, n);
    int res = 0;
    for (int i = 1; i <= n; i++) {
        int a;
        scanf(" %d", &a);
        res += query(1, 1, n, 1, Aidx[a] - 1);
        update(1, 1, n, Aidx[a]);
    }
    printf("%d", res);
    return 0;
}
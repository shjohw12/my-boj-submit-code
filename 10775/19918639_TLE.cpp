#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 1e5+5;

int tree[nsize*4];

int init(int node, int start, int end) {
    if (start == end) return tree[node] = start;
    return tree[node] = max(init(node*2, start, (start+end)/2),
    init(node*2+1, (start+end)/2+1, end));
}

void update(int node, int start, int end, int m) {
    if (tree[node] == m) {
        if (start == end) tree[node] = -1;
        else {
            if (tree[node*2] >= m) update(node*2, start, (start+end)/2, m);
            update(node*2+1, (start+end)/2+1, end, m);
            tree[node] = max(tree[node*2], tree[node*2+1]);
        }
    }
    else {
        if (start == end) return;
        if (tree[node*2] >= m) update(node*2, start, (start+end)/2, m);
        update(node*2+1, (start+end)/2+1, end, m);
    }
}

int query(int node, int start, int end, int left, int right) {
    if (end < left || start > right || left > right) return -1;
    if (left <= start && end <= right) return tree[node];
    return max(query(node*2, start, (start+end)/2, left, right),
    query(node*2+1, (start+end)/2+1, end, left, right));
}

int main() {
    int g, p;
    scanf("%d%d", &g, &p);
    init(1, 1, g);
    for (int i = 0; i < p; i++) {
        int a;
        scanf("%d", &a);
        int m = query(1, 1, g, 1, a);
        if (m < 0) {
            printf("%d", i);
            break;
        }
        update(1, 1, g, m);
    }
    return 0;
}
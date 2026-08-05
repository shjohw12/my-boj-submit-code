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
const int nsize = 1e5+1;

int A[nsize];
vector <int> tree[nsize*4];

void init(int node, int start, int end) {
    if (start == end) {
        tree[node].pb(A[start]);
        return;
    }
    init(node*2, start, (start+end)/2);
    init(node*2+1, (start+end)/2+1, end);
    vector <int> v1 = tree[node*2];
    vector <int> v2 = tree[node*2+1];
    auto i1 = v1.begin();
    auto i2 = v2.begin();
    while (i1 != v1.end() && i2 != v2.end()) {
        if (*i1 < *i2) {
            tree[node].pb(*i1);
            i1++;
        }
        else {
            tree[node].pb(*i2);
            i2++;
        }
    }
    if (i1 == v1.end()) {
        for (; i2 != v2.end(); i2++) tree[node].pb(*i2);
    }
    else {
        for (; i1 != v1.end(); i1++) tree[node].pb(*i1);
    }
}

int query(int node, int start, int end, int left, int right, int k) {
    if (right < start || end < left) return 0;
    if (left <= start && end <= right) {
        vector <int> v = tree[node];
        int l = 0;
        int r = v.size() - 1;
        int h;
        while (1) {
            h = (l + r) / 2;
            if (l == h) break;
            if (v[h] <= k) l = h;
            else r = h;
        }
        int s;
        if (v[r] <= k) s = r + 1;
        else if (v[l] > k) s = l;
        else s = r;
        return v.size() - s;
    }
    return query(node*2, start, (start+end)/2, left, right, k) +
    query(node*2+1, (start+end)/2+1, end, left, right, k);
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) scanf(" %d", A+i);
    init(1, 1, n);
    int m;
    scanf(" %d", &m);
    while (m--) {
        int a, b, k;
        scanf(" %d %d %d", &a, &b, &k);
        printf("%d\n", query(1, 1, n, a, b, k));
    }
    return 0;
}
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
    init(node<<1, start, (start+end)>>1);
    init(node<<1|1, ((start+end)>>1)+1, end);
    vector <int> v1 = tree[node<<1];
    vector <int> v2 = tree[(node<<1)+1];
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
        return v.end() - upper_bound(v.begin(), v.end(), k);
    }
    return query(node<<1, start, (start+end)>>1, left, right, k) +
    query(node<<1|1, ((start+end)>>1)+1, end, left, right, k);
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
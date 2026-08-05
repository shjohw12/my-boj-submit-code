#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 1e5+5;
const ll inf = 1e11+5;

struct query {
    int type, order, idx, left, right;
};

ll A[nsize];
ll tree[nsize*4];
vector <query> qv;
ll res[nsize];

ll init(int node, int start, int end) {
    if (start == end) return tree[node] = A[start];
    return tree[node] = init(node*2, start, (start+end)/2) +
    init(node*2+1, (start+end)/2+1, end);
}

void update(int node, int start, int end, int idx, ll val) {
    tree[node] += val;
    if (start == end) return;
    if (idx <= (start + end) / 2) update(node*2, start, (start+end)/2, idx, val);
    else update(node*2+1, (start+end)/2+1, end, idx, val);
}

ll solve(int node, int start, int end, int left, int right) {
    if (end < left || start > right || left > right) return 0;
    if (left <= start && end <= right) return tree[node];
    return solve(node*2, start, (start+end)/2, left, right) +
    solve(node*2+1, (start+end)/2+1, end, left, right);
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf("%lld", A+i);
    }
    int m;
    scanf("%d", &m);
    for (int i = 1, j = 1; i <= m; i++) {
        int a, b, c;
        scanf("%d%d%d", &a,&b,&c);
        if (a < 2) {
            qv.pb({1, j++, b, c, 0});
        }
        else {
            int d;
            scanf("%d", &d);
            qv.pb({2, b, i, c, d});
        }
    }
    sort(qv.begin(), qv.end(), [&](query q1, query q2) {
        if (q1.order != q2.order) return q1.order < q2.order;
        return q1.type < q2.type;
    });
    init(1, 1, n);
    for (int i = 1; i <= m; i++) res[i] = inf;
    for (query q : qv) {
        if (q.type < 2) {
            update(1, 1, n, q.idx, q.left - A[q.idx]);
            A[q.idx] = q.left;
        }
        else {
            res[q.idx] = solve(1, 1, n, q.left, q.right);
        }
    }
    for (int i = 1; i <= m; i++) {
        if (res[i] < inf) printf("%lld\n", res[i]);
    }
    return 0;
}
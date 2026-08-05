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

int n;
ll A[nsize];
ll tree[nsize];

ll solve(int idx) {
    ll res = 0;
    while (idx > 0) {
        res += tree[idx];
        idx -= (idx & -idx);
    }
    return res;
}

void update(int idx, ll val) {
    while (idx <= n) {
        tree[idx] += val;
        idx += (idx & -idx);
    }
}


int main() {
    int m, k;
    scanf("%d %d %d", &n, &m, &k);
    m += k;
    for (int i = 1; i <= n; i++) {
        ll t;
        scanf(" %lld", &t);
        A[i] = t;
        update(i, t);
    }
    while (m--) {
        ll a, b, c;
        scanf(" %lld %lld %lld", &a, &b, &c);
        if (a > 1) printf("%lld\n", solve(c) - solve(b-1));
        else {
            update(b, c - A[b]);
            A[b] = c;
        }
    }
    return 0;
}
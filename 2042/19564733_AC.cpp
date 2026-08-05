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

ll tree[nsize*2];
int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);
    m += k;
    for (int i = 0; i < n; i++) {
        ll t;
        scanf(" %lld", &t);
        tree[n + i] = t;
    }
    for (int i = n-1; i > 0; i--) {
        tree[i] = tree[i*2] + tree[i*2+1];
    }
    while (m--) {
        ll a, b, c;
        scanf(" %lld %lld %lld", &a, &b, &c);
        b--;
        if (a > 1) {
            ll res = 0;
            for (b += n, c += n; b < c; b /= 2, c /= 2) {
                if (b & 1) res += tree[b++];
                if (c & 1) res += tree[--c];
            }
            printf("%lld\n", res);
        }
        else {
            ll val = c - tree[n + b];
            for (tree[b += n] += val; b > 1; b /= 2) tree[b/2] = tree[b] + tree[b^1];
        }
    }
    return 0;
}
#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long LL;
typedef pair <int, int> pii;
typedef pair <LL, LL> pll;
const int nmax = 1e5+5;

int n;
LL A[nmax];
LL res;

void f(int l, int r) {
    LL ll = A[(l+r)/2];
    LL rr = A[(l+r)/2+1];
    LL h;
    if (ll >= rr) {
        h = ll;
        res = max(res, h);
        ll = rr = (l+r)/2;
    }
    else {
        h = rr;
        res = max(res, h);
        ll = rr = (l+r)/2+1;
    }
    while (ll > 0 || rr < n-1) {
        if (ll == 0) {
            h = min(h, A[++rr]);
            res = max(res, h*(rr-ll+1));
        }
        else if (rr == n-1) {
            h = min(h, A[--ll]);
            res = max(res, h*(rr-ll+1));
        }
        else {
            if (A[ll-1] > A[rr+1]) {
                h = min(h, A[--ll]);
                res = max(res, h*(rr-ll+1));
            }
            else {
                h = min(h, A[++rr]);
                res = max(res, h*(rr-ll+1));
            }
        }
    }
    if (l == r) return;
    if (r-l == 1) {
        f(l, l);
        f(r, r);
        return;
    }
    f(l, (l+r)/2);
    f((l+r)/2+1, r);
}

int main() {
    while (1) {
        scanf("%d", &n);
        if (n == 0) return 0;
        for (int i = 0; i < n; i++) scanf("%lld", A+i);
        res = 0;
        f(0, n-1);
        printf("%lld\n", res);
    }
    return 0;
}
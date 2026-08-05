#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

int A[35];
map <ll, ll> m1, m2, tmp;
int main() {
    int n, c;
    scanf("%d%d", &n,&c);
    for (int i=0; i<n; i++) scanf("%d", A+i);
    sort(A, A+n);
    m1[0] = m2[0] = 1;
    for (int i=0; i<n/2; i++) {
        int cur = A[i];
        tmp.clear();
        for (pll p : m1) {
            if (p.fi+cur > c) break;
            tmp[p.fi+cur] = p.se;
        }
        for (pll t : tmp) m1[t.fi] += t.se;
    }
    for (int i=n/2; i<n; i++) {
        int cur = A[i];
        tmp.clear();
        for (pll p : m2) {
            if (p.fi+cur > c) break;
            tmp[p.fi+cur] = p.se;
        }
        for (pll t : tmp) m2[t.fi] += t.se;
    }
    ll res = 0;
    for (pll p1 : m1) {
        for (pll p2 : m2) {
            if (p1.fi+p2.fi > c) break;
            res += p1.se*p2.se;
        }
    }
    printf("%lld\n", res);
    return 0;
}
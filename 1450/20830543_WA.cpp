#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <int, ll> pil;
const int nmax = 2e5+5;

int a1[20], a2[20];
map <int, ll> m1, m2;
map <int, ll> tmp;
int main() {
    int n, c;
    scanf("%d%d", &n,&c);
    for (int i=0; i<n/2; i++) scanf("%d", a1+i);
    for (int i=n/2; i<n; i++) scanf("%d", a2+i);
    m1[0] = m2[0] = 1;
    for (int i=0; i<n/2; i++) {
        int cur = a1[i];
        tmp.clear();
        for (pil p : m1) {
            if (p.fi+cur > c) break;
            tmp[p.fi+cur] = p.se;
        }
        for (pil t : tmp) m1[t.fi] += t.se;
    }
    for (int i=n/2; i<n; i++) {
        int cur = a2[i];
        tmp.clear();
        for (pil p : m2) {
            if (p.fi+cur > c) break;
            tmp[p.fi+cur] = p.se;
        }
        for (pil t : tmp) m2[t.fi] += t.se;
    }
    ll res = 0;
    for (pil p1 : m1) {
        for (pil p2 : m2) {
            if (p1.fi+p2.fi > c) break;
            res += p1.se*p2.se;
        }
    }
    printf("%lld\n", res);
    return 0;
}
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

int A[35];
map <int, ll> m;
map <int, ll> tmp;
int main() {
    int n, c;
    scanf("%d%d", &n,&c);
    for (int i=0; i<n; i++) scanf("%d", A+i);
    m[0] = 1;
    for (int i=0; i<n; i++) {
        int cur = A[i];
        tmp.clear();
        for (pil p : m) {
            if (p.fi+cur <= c) tmp[p.fi+cur] = p.se;
        }
        for (pil t : tmp) m[t.fi] += t.se;
    }
    ll res = 0;
    for (pil p : m) res += p.se;
    printf("%d\n", res);
    return 0;
}
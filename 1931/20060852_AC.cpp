#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e5+5;

pii A[nmax];
int main() {
    int n;
    scanf("%d", &n);
    for (int i=0; i<n; i++) {
        int a, b;
        scanf("%d%d", &a,&b);
        A[i] = {a,b};
    }
    sort(A, A+n, [&](pii p1, pii p2) {
        if (p1.se != p2.se) return p1.se < p2.se;
        return p1.fi < p2.fi;
    });
    int t = 0, res = 0;
    for (int i=0; i<n; i++) {
        if (t <= A[i].fi) {
            res++;
            t = A[i].se;
        }
    }
    printf("%d", res);
    return 0;
}
#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e5+5;

int f(int m, int d) {
    if (m == 1) return d;
    if (m == 2) return 31 + d;
    if (m == 3) return 59 + d;
    if (m == 4) return 90 + d;
    if (m == 5) return 120 + d;
    if (m == 6) return 151 + d;
    if (m == 7) return 181 + d;
    if (m == 8) return 212 + d;
    if (m == 9) return 243 + d;
    if (m == 10) return 273 + d;
    if (m == 11) return 304 + d;
    return 334 + d;
}

pii A[N];
int X[N], Y[N];
int main() {
    int n;
    scanf("%d", &n);
    for (int i=0; i<n; i++) {
        int a, b, c, d;
        scanf("%d%d%d%d", &a,&b,&c,&d);
        int x = f(a, b);
        int y = f(c, d) - 1;
        A[i] = {x, y};
    }
    sort(A, A+n);
    for (int i=0; i<n; i++) {
        X[i] = A[i].fi;
        Y[i] = A[i].se;
    }
    int cur = 60, previdx = 0, res = 0;
    while (cur <= 334) {
        int idx = upper_bound(X, X+n, cur) - X;
        int ri = 0;
        for (int i=idx-1; i>=previdx; i--) ri = max(ri, Y[i]);
        if (ri < cur) {
            printf("0");
            return 0;
        }
        cur = ri+1;
        previdx = idx;
        res++;
    }
    printf("%d\n", res);
    return 0;
}
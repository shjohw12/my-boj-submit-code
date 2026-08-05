#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <double, double> pdd;
pdd operator-(pdd p1, pdd p2) { return {p1.fi-p2.fi, p1.se-p2.se}; }
const int N = 1e3+5;

pii A[N];

double dist(pdd a, pdd b) {
    a = a-b;
    return sqrt(a.fi*a.fi + a.se*a.se);
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i=0; i<n; i++) {
        int a,b;
        scanf("%d%d", &a,&b);
        A[i] = {a,b};
    }
    double mind = 1e5;
    int resx, resy;
    for (int i=0; i<n; i++) {
        double curmaxd = 0.0;
        for (int j=0; j<n; j++) {
            if (i == j) continue;
            double curd = dist(A[i], A[j]);
            if (curd > curmaxd) curmaxd = curd;
        }
        if (curmaxd < mind) {
            mind = curmaxd;
            resx = A[i].fi, resy = A[i].se;
        }
    }
    printf("%d %d\n", resx, resy);
    return 0;
}
#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <double, double> pdd;
pdd operator+(pdd p1, pdd p2) { return {p1.fi+p2.fi, p1.se+p2.se}; }
pdd operator-(pdd p1, pdd p2) { return {p1.fi-p2.fi, p1.se-p2.se}; }
double operator*(pdd p1, pdd p2) { return {p1.fi*p2.fi + p1.se*p2.se}; }
double operator%(pdd p1, pdd p2) { return {p1.fi*p2.se - p1.se*p2.fi}; }

const int N = 1e3+5;
const double eps = 1e-9;
pdd A[N];

double dist(pdd a, pdd b) {
    a = a-b;
    return sqrt(a.fi*a.fi + a.se*a.se);
}

pdd crosspoint(pdd a, pdd b, pdd c, pdd d) {
    double det = (b-a)%(d-c);
    double weight = (c-a)%(d-c)/det;
    b = b-a;
    b.fi *= weight, b.se *= weight;
    return a+b;
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i=0; i<n; i++) {
        int a,b;
        scanf("%d%d", &a,&b);
        A[i] = {a,b};
    }
    double maxd = 0.0;
    pdd lp, rp;
    for (int i=0; i<n-1; i++) {
        pdd p1 = A[i];
        for (int j=i+1; j<n; j++) {
            pdd p2 = A[j];
            double curd = dist(p1, p2);
            if (curd > maxd) {
                maxd = curd;
                lp = p1, rp = p2;
            }
        }
    }
    pdd mp = {(lp.fi+rp.fi)/2, (lp.se+rp.se)/2};
    pdd otherp;
    if (lp.fi == rp.fi) otherp = {mp.fi+1, mp.se};
    else if (lp.se == rp.se) otherp = {mp.fi, mp.se+1};
    else {
        double m = (rp.fi-lp.fi)/(lp.se-rp.se);
        otherp = {mp.fi+1, mp.se+m};
    }
    double resd = 1.0e6, resx, resy;
    for (int i=0; i<n; i++) {
        pdd curp = A[i];
        double ip = (lp-mp)*(curp-mp), curd;

        if (ip > eps) curd = dist(curp, rp);
        else curd = dist(curp, lp);

        if (curd < resd) {
            resd = curd;
            pdd cp;
            if (ip < 0) cp = crosspoint(lp, curp, mp, otherp);
            else if (ip > eps) cp = crosspoint(rp, curp, mp, otherp);
            else cp = curp;
            resx = cp.fi, resy = cp.se;
        }
    }
    printf("%lf %lf", resx, resy);
    return 0;
}
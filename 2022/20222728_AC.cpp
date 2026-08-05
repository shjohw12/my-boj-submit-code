#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

int main() {
    double x,y,c;
    scanf("%lf%lf%lf", &x,&y,&c);
    double l = 0.0, r = min(x, y);
    for (int i = 1; i < 100; i++) {
        double mid = (l+r)/2;
        double X = sqrt(x*x-mid*mid), Y = sqrt(y*y-mid*mid);
        if ((X*Y / (X+Y)) < c) r = mid;
        else l = mid;
    }
    printf("%lf", l);
    return 0;
}
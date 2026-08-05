#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;

double dist(double a1, double a2, double a3, double b1, double b2, double b3) {
    return sqrt((b1-a1)*(b1-a1) + (b2-a2)*(b2-a2) + (b3-a3)*(b3-a3));
}


int main() {
    int a1,a2,a3,b1,b2,b3,c1,c2,c3;
    scanf("%d%d%d%d%d%d%d%d%d",&a1,&a2,&a3,&b1,&b2,&b3,&c1,&c2,&c3);
    double x1=a1, x2=a2, x3=a3, y1=b1, y2=b2, y3=b3, z1=c1, z2=c2, z3=c3;
    for (int i = 1; i <= 20; i++) {
        double h1 = (x1+y1)/2, h2 = (x2+y2)/2, h3 = (x3+y3)/2;
        if (dist(x1,x2,x3,z1,z2,z3) < dist(y1,y2,y3,z1,z2,z3)) {
            y1 = h1, y2 = h2, y3 = h3;
        }
        else {
            x1 = h1, x2 = h2, x3 = h3;
        }
    }
    printf("%f",dist(x1,x2,x3,z1,z2,z3));
    return 0;
}
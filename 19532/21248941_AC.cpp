#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

int main() {
    int a,b,c,d,e,f;
    scanf("%d%d%d%d%d%d",&a,&b,&c,&d,&e,&f);
    for (int x=-999; x<=999; x++) {
        for (int y=-999; y<=999; y++) {
            if (a*x+b*y == c && d*x+e*y == f) {
                printf("%d %d\n", x, y);
                return 0;
            }
        }
    }
    return 0;
}
#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define Abs(x) ( ((x) < 0) ? (-(x)) : (x) )
#define Min(x, y) ( ((x) < (y)) ? (x) : (y) )
#define Max(x, y) ( ((x) > (y)) ? (x) : (y) )
#define Rep(i, x, y) ( for (int i = x; i <= y; i++) )
#define Swap(x, y) { \
    pll Tmp = x; \
    x = y; \
    y = Tmp; \
}
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <int, ll> pil;
typedef pair <ll, int> pli;
const int Size = 1e9;
typedef pair <pll, pll> line;

int ccw(pll a, pll b, pll c) {
    pll p1 = mp(b.first - a.first, b.second - a.second);
    pll p2 = mp(c.first - a.first, c.second - a.second);
    ll dir = p1.first * p2.second - p1.second * p2.first;
    if (dir > 0) return 1;
    if (dir < 0) return -1;
    return 0;
}

bool cross(line a, line b) {
    int t1 = ccw(a.first, a.second, b.first) * ccw(a.first, a.second, b.second);
    int t2 = ccw(b.first, b.second, a.first) * ccw(b.first, b.second, a.second);
    if (t1 == 0 && t2 == 0) {
        if (a.first > a.second) Swap(a.first, a.second);
        if (b.first > b.second) Swap(b.first, b.second);
        return !(a.second < b.first || b.second < a.first);
    }
    return t1 <= 0 && t2 <= 0;
}

int main() {
    pll p1, p2, p3, p4;
    scanf("%lld %lld %lld %lld %lld %lld %lld %lld", &(p1.first), &(p1.second), &(p2.first), &(p2.second), &(p3.first), &(p3.second), &(p4.first), &(p4.second));
    line l1 = mp(p1, p2), l2 = mp(p3, p4);
    printf("%d", cross(l1, l2));
    return 0;
}
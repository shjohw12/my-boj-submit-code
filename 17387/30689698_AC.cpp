#include<bits/stdc++.h>
using namespace std;
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


#define x first
#define y second

template<typename T>
using Point = pair<T,T>;

template<typename T>
Point<T> operator+(Point<T> l, Point<T> r) { return Point<T>(l.x + r.x, l.y + r.y); }

template<typename T>
Point<T> operator-(Point<T> l, Point<T> r) { return Point<T>(l.x - r.x, l.y - r.y); }

template<typename T>
T operator*(Point<T> l, Point<T> r) { return l.x * r.x + l.y * r.y; }

template<typename T>
T operator/(Point<T> l, Point<T> r) { return l.x * r.y - l.y * r.x; }

template<typename T>
int ccw(Point<T> a, Point<T> b, Point<T> c) {
    T d = (b-a) / (c-a);
    return d < 0 ? -1 : d > 0;
    // return d < -eps ? -1 : d > eps;
}

template<typename T>
int ang(Point<T> a, Point<T> b, Point<T> c) {
    T d = (a-b) * (c-b);
    return d < 0 ? -1 : d > 0;
    // return d < -eps ? -1 : d > eps;
}

template<typename T>
T dist2(Point<T> a, Point<T> b) {
    return (a-b) * (a-b);
}

template<typename T>
bool intersect(Point<T> a, Point<T> b, Point<T> c, Point<T> d) {
    // AB를 기준으로 C의 위치
    int c1 = ccw(a,b,c);
    // AB를 기준으로 D의 위치
    int c2 = ccw(a,b,d);

    // 네 점이 일직선 위에 있는 경우
    if (!(c1 || c2)) {
        if (a > b) swap(a, b);
        if (c > d) swap(c, d);
        // A C B D 또는 C A D B 또는 A C D B 또는 C A B D 순서이면 교차
        return c <= b && a <= d;
    }

    // CD를 기준으로 A의 위치
    int c3 = ccw(c,d,a);
    // CD를 기준으로 B의 위치
    int c4 = ccw(c,d,b);

    // C,D가 AB를 기준으로 반대쪽에, A,B가 CD를 기준으로 반대쪽에 있으면 교차
    return c1 != c2 && c3 != c4;
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int a,b,c,d; cin>>a>>b>>c>>d;
    int x,y,z,w; cin>>x>>y>>z>>w;

    cout<<intersect(Point<int>(a,b), Point<int>(c,d), Point<int>(x,y), Point<int>(z,w))<<'\n';

    return 0;
}
#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair <int, int>;
using pp = pair <pii, pii>;

pii operator+(pii a, pii b) { return {a.fi+b.fi, a.se+b.se}; }
pii operator-(pii a, pii b) { return {a.fi-b.fi, a.se-b.se}; }
// 상수배
pii operator*(int a, pii b) { return {a*b.fi, a*b.se}; }
// 내적
int operator*(pii a, pii b) { return a.fi*b.fi + a.se*b.se; }
// 외적
int operator%(pii a, pii b) { return a.fi*b.se - a.se*b.fi; }

int ccw(pii a, pii b, pii c) {
    int dir = (b-a)%(c-a);
    return dir == 0 ? 0 : (dir > 0 ? 1 : -1);
}

bool cross(pp a, pp b) {
    pii A = a.fi, B = a.se, C = b.fi, D = b.se;
    // AB를 기준으로 C, D의 위치. CD를 기준으로 A, B의 위치.
    int c1 = ccw(A, B, C)*ccw(A, B, D),
    c2 = ccw(C, D, A)*ccw(C, D, B);
    // 네 점이 일직선 위에 있는 경우
    if (ccw1 == 0 && ccw2 == 0) {
        if (A > B) swap(A, B);
        if (C > D) swap(C, D);
        // A C B D 순서이면 교차
        return C <= B && A <= D;
    }
    return ccw1 <= 0 && ccw2 <= 0;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    pp a,b;
    int x1,y1,x2,y2; cin>>x1>>y1>>x2>>y2;
    a={{x1,y1},{x2,y2}}; cin>>x1>>y1>>x2>>y2;
    b={{x1,y1},{x2,y2}};
    cout << cross(a, b)?1:0;
    return 0;
}
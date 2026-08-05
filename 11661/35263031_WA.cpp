#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



int eea(int a, int b, int &x, int &y) {
    if (b == 0) {
        x = 1, y = 0;
        return a;
    }
    int q = a / b;
    int ret = eea(b, a - b * q, x, y);
    y = x - (x = y) * q;
    return ret;
}



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int a, b, c, x1, x2, y1, y2; cin >> a >> b >> c >> x1 >> x2 >> y1 >> y2;

    if (x1 > x2 || y1 > y2) {
        cout << 0 << '\n';
        return 0;
    }

    c = -c;

    if (a == 0 && b == 0) {
        cout << (c == 0 ? (x2 - x1 + 1) * (y2 - y1 + 1) : 0) << '\n';
        return 0;
    }


    if (b == 0) {
        swap(a, b);
        swap(x1, y1);
        swap(x2, y2);
    }


    if (a == 0) {
        if (c % b != 0) {
            cout << 0 << '\n';
        }
        else {
            int q = c / b;
            cout << (y1 <= q && q <= y2 ? (x2 - x1 + 1) : 0) << '\n';
        }
        return 0;
    }

    if (c < 0) {
        a = -a, b = -b;
    }

    if (a < 0) {
        a = -a;
        int nx2 = -x1, nx1 = -x2;
        x1 = nx1, x2 = nx2;
    }


    if (b < 0) {
        b = -b;
        int ny2 = -y1, ny1 = -y2;
        y1 = ny1, y2 = ny2;
    }


    int x, y;
    int g = eea(a, b, x, y);

    if (c % g != 0) {
        cout << 0 << '\n';
        return 0;
    }

    x *= c / g, y *= c / g;

    int A = a / g, B = b / g;

    swap(a, A);
    swap(b, B);


    int mn1 = x1 - x >= 0 ? (x1 - x + b - 1) / b : -((x - x1) / b);
    int mn2 = y1 - y >= 0 ? (y1 - y + a - 1) / a : -((y - y1) / a);

    int mx1 = x2 - x >= 0 ? (x2 - x) / b : -((x - x2 + b - 1) / b);
    int mx2 = y2 - y >= 0 ? (y2 - y) / a : -((y - y2 + a - 1) / a);

    cout << max(0LL, min(mx1, mx2) - max(mn1, mn2) + 1) << '\n';




    return 0;
}
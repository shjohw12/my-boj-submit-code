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

    int R = x > x2 ? x - (x - x2 + B - 1) / B * B : x + (x2 - x) / B * B;

    int L = x < x1 ? x + (x1 - x + B - 1) / B * B : x - (x - x1) / B * B;


    if (L > R) {
        cout << 0 << '\n';
        return 0;
    }

    int l = (c - a * R) / b;
    int r = (c - a * L) / b;

    if (l > r) {
        cout << 0 << '\n';
        return 0;
    }

    if (r > y2) {
        r -= (r - y2 + A - 1) / A * A;
    }

    if (l < y1) {
        l += (y1 - l + A - 1) / A * A;
    }

    if (l > r) {
        cout << 0 << '\n';
        return 0;
    }

    R = (c - b * l) / a;
    L = (c - b * r) / a;

    if (L > R) {
        cout << 0 << '\n';
        return 0;
    }

    cout << max(0LL, (R - L) / B + 1) << '\n';



    return 0;
}
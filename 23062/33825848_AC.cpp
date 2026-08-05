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

// ax == b (mod n) (0 <= b < n)
// cx == d (mod m) (0 <= d < m)
int crt(int a, int b, int n, int c, int d, int &m) {
    int g = gcd(a, gcd(b, n));
    a /= g, b /= g, n /= g;

    int inv, _;
    if (eea(a, n, inv, _) != 1) {
        return -1;
    }
    b *= inv;

    g = gcd(c, gcd(d, m));
    c /= g, d /= g, m /= g;

    if (eea(c, m, inv, _) != 1) {
        return -1;
    }
    d *= inv;

    g = eea(n, m, inv, _);
    if ((d - b) % g) {
        return -1;
    }
    n /= g;
    m *= n;
    // now, m is new modular

    int ret = (__int128(n) * inv % m * (d - b) + b) % m;
    if (ret < 0) {
        ret += m;
    }
    return ret;
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int TC; cin >> TC;

    while (TC--) {
        int A, B, C, a, b, c; cin >> A >> B >> C >> a >> b >> c;
        int x = crt(1, a, A, 1, b, B);
        if (x == -1) {
            cout << -1 << '\n';
            continue;
        }
        x = crt(1, c, C, 1, x, B);
        if (x == -1) {
            cout << -1 << '\n';
            continue;
        }
        if (x == 0) {
            x = B;
        }
        cout << x << '\n';
    }





    return 0;
}
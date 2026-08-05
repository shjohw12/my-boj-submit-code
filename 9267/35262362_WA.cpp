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


    int a, b, s; cin >> a >> b >> s;

    if (a == 0 && b == 0) {
        cout << (s == 0 ? "YES" : "NO") << '\n';
    }
    else {
        int x, y;
        int g = eea(a, b, x, y);
        if (s % g != 0) {
            cout << "NO" << '\n';
        }
        else {
            x *= s / g, y *= s / g;

            int l = -x;

            int A = a / g, B = b / g;

            int z;

            if (l >= 0) {
                z = (l + B - 1) / B;
            }
            else {
                z = l / B;
            }


            x += z * B;
            y -= z * A;

            if (y < 0) {
                cout << "NO" << '\n';
                return 0;
            }

            if (gcd(gcd(x, B), gcd(y, A)) != 1) {
                cout << "NO" << '\n';
                return 0;
            }

            if (gcd(x, y) != 1) {
                x += B;
                y -= A;
            }

            if (y < 0) {
                cout << "NO" << '\n';
                return 0;
            }

            cout << "YES" << '\n';
        }

    }





    return 0;
}
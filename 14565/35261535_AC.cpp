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

    int n, a; cin >> n >> a;

    cout << (n - a) % n << ' ';

    int x, y;
    if (eea(a, n, x, y) == 1) {
        x = (x + n) % n;
        cout << x;
    }
    else {
        cout << -1;
    }


    cout << '\n';






    return 0;
}
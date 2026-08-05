#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;







signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int TC; cin >> TC;

    while (TC--) {
        int a, b, c; cin >> a >> b >> c;
        int s = a + 2 * b + 3 * c;
        if (s & 1) {
            cout << "No" << '\n';
            continue;
        }
        if (c == 0) {
            cout << ((b % 2 == 0 || a > 0) ? "Yes" : "No") << '\n';
        }
        else {
            cout << (a >= c ? "Yes" : "No") << '\n';
        }
    }







    return 0;
}
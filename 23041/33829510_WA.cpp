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




    int n, m; cin >> n >> m;
    if (n > m) {
        swap(n, m);
    }
    if (n == m) {
        cout << 4 * n * n << '\n';
    }
    else {
        int g = gcd(n, m);
        cout << g * g << '\n';
    }




    return 0;
}
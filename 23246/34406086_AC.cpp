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


    int n; cin >> n;
    using ti = tuple<int, int, int>;
    vector<ti> a(n);
    for (auto &[i, j, k] : a) {
        int b, p, q, r; cin >> b >> p >> q >> r;
        i = p * q * r;
        j = p + q + r;
        k = b;
    }

    sort(all(a));

    for (int i = 0; i < 3; i++) {
        auto &[_, __, j] = a[i];
        cout << j << ' ';
    }

    cout << '\n';







    return 0;
}
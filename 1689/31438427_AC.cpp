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
    vector<pi> v;
    for (int i = 1; i <= n; i++) {
        int a, b; cin >> a >> b;
        a <<= 1, b <<= 1;
        v.push_back(pi(a + 1, 0));
        v.push_back(pi(b - 1, 1));
    }

    sort(all(v));

    int res = 0;
    int cnt = 0;

    for (int i = 0; i < sz(v); i++) {
        auto [_,b] = v[i];
        if (b == 0) {
            res = max(res, ++cnt);
        }
        else {
            --cnt;
        }
    }

    cout << res << '\n';

    return 0;
}
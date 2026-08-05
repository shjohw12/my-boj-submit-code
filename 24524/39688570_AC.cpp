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
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);

    string s, t; cin >> s >> t;
    vector<int> inv(26, -1);

    for (int i = 0; i < sz(t); i++) {
        inv[t[i] - 'a'] = i;
    }

    vector<int> v(sz(t));

    for (int i = 0; i < sz(s); i++) {
        int j = inv[s[i] - 'a'];
        if (j != -1) {
            if (j == 0 || v[j - 1] >= v[j] + 1) {
                ++v[j];
            }
        }
    }

    cout << v.back() << '\n';







    return 0;
}
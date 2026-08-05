#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
void debug_out() { cerr << endl; }
template<typename Head, typename... Tail>
void debug_out(Head H, Tail... T) { cerr << " " << H, debug_out(T...); }
#define debug(...) cerr << #__VA_ARGS__ << " =", debug_out(__VA_ARGS__)
#else
#define debug(...) 0xF
#endif










signed main() {
#ifdef LOCAL
    freopen("debug", "w", stderr);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);



    int a, b, c; cin >> a >> b >> c;
    int d, e, f; cin >> d >> e >> f;
    int x = a * 360 + b * 30 + c;
    int y = d * 360 + e * 30 + f;

    vector<int> res(3);

    res[1] = min(36LL, (y - x) / 30);
    res[2] = y - x;

    int z = y - x;

    for (int i = 1, a = -1;; i++) {
        z -= 360;
        if (z < 0) {
            break;
        }
        if (i & 1) {
            ++a;
        }
        res[0] += a + 15;
    }

    cout << res[0] << ' ' << res[1] << '\n';
    cout << res[2];
    cout << "days" << '\n';










    return 0;
}
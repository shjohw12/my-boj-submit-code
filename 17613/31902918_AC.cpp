#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


int solve(int le, int ri) {
    if (le > ri) return 0;

    int lg = __lg(ri + 1);
    int j = (1LL << lg) - 1;

    if (le > j) {
        return lg + solve(le - j, ri - j);
    }

    int ret = lg + solve(1, ri - j);

    --lg;
    j = (1LL << lg) - 1;

    ret = max(ret, lg + solve(max(le - j, int(1)), j));

    return ret;
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int TC; cin >> TC;
    while (TC--) {
        int x, y; cin >> x >> y;
        cout << solve(x, y) << '\n';
    }


    return 0;
}
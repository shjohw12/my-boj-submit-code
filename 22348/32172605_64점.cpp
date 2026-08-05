#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int mod = int(1e9) + 7;

unordered_map<ll, int> dp;

int solve(int a, int b, int r) {
    auto it = dp.find(ll(a) << 40 | ll(b) << 20 | r);
    if (it != dp.end()) return it->second;

    int &ret = dp[ll(a) << 40 | ll(b) << 20 | r];
    ret = 1;

    if (a >= r) {
        ret += solve(a - r, b, r + 1);
        if (ret >= mod) ret -= mod;
    }
    if (b >= r) {
        ret += solve(a, b - r, r + 1);
        if (ret >= mod) ret -= mod;
    }
    return ret;
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int TC; cin >> TC;
    while (TC--) {
        int a, b; cin >> a >> b;
        cout << (solve(a, b, 1) - 1 + mod) % mod << '\n';
    }


    return 0;
}
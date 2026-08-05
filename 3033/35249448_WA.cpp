#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



using hsh = unsigned long long;
hsh pw[200200] = { 1 };

using myset = gp_hash_table<hsh, null_type>;


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    for (int i = 1; i <= 200'000; i++) {
        pw[i] = pw[i - 1] * 127;
    }

    int n; string s; cin >> n >> s;

    int res = 0;

    for (int le = 1, ri = n - 1; le <= ri;) {
        int mid = (le + ri) / 2;

        hsh H = 0;

        bool ok = false;

        myset se;

        for (int lp = 0, rp = -1;;) {

            while (rp - lp + 1 < mid) {
                ++rp;
                H += pw[mid - 1 - rp + lp] * s[rp];
            }

            if (se.find(H) != se.end()) {
                ok = true;
                break;
            }

            se.insert(H);

            if (rp == n - 1) {
                break;
            }


            H -= s[lp] * pw[mid - 1];
            H *= 127;
            ++lp;
        }

        if (ok) {
            res = mid;
            le = mid + 1;
        }
        else {
            ri = mid - 1;
        }
    }

    cout << res << '\n';






    return 0;
}
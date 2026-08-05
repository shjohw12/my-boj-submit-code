#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


int solve(int le, int ri, bool z) {
    if (le > ri) return -1;
    int mid = (le + ri) / 2;
    cout << "? " << mid << endl;
    int x; cin >> x;
    if (le == ri) {
        if (x == 0) return -1;
        if (z == 0) return solve(le, ri, 1);
        if (ri < 2399) {
            cout << "? " << ri + 1 << endl;
            cin >> x;
            if (x == 1) return -1;
        }
        return le;
    }

    if (x == 0) return solve(le, mid - 1, z);

    if (z == 0) {
        int ret = solve(le, mid - 1, 1);
        if (ret == -1) ret = solve(mid, ri, 0);
        assert(~ret);
        return ret;
    }
    return solve(mid, ri, 1);
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int TC; cin >> TC;
    while (TC--) {
        int ret = solve(2100, 2399, 0);
        cout << "! " << ret << endl;
    }


    return 0;
}
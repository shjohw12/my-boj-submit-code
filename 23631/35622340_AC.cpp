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




    int TC; cin >> TC;
    while (TC--) {
        int n, k; cin >> n >> k;

        int here = -1;
        for (int le = 0, ri = 1e5; le <= ri;) {
            int mid = (le + ri) / 2;
            if (mid * (mid + 1) / 2 * k <= n - 1) {
                here = mid;
                le = mid + 1;
            }
            else {
                ri = mid - 1;
            }
        }

        assert(~here);

        int left = n - 1 - here * (here + 1) / 2 * k;

        if (here & 1) {
            cout << (here + 1) / 2 * k - left;
            cout << " L" << '\n';
        }
        else {
            cout << -(here + 1) / 2 * k + left;
            cout << " R" << '\n';
        }


    }









    return 0;
}
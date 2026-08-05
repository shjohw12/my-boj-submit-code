#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
constexpr ll inf = 0x3f3f3f3f3f3f3f3f;
constexpr ll minf = 0xc0c0c0c0c0c0c0c0;





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;
    vector<pi> a(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i].first;
        a[i].second = i;
    }

    sort(all(a));

    for (int i = 0; i < n; i++) {
        a[i].first = i;
        swap(a[i].first, a[i].second);
    }

    int lcost = 0, rcost = 0;

    for (int i = 0; i < n; i++) {
        if (a[i].first < a[i].second) {
            ++rcost;
        }
    }

    int res = inf;


    for (int lp = -1, rp = -1;;) {
        int last = 0;

        while (rp < n - 1 && a[rp + 1].first >= last) {
            ++rp;
            last = a[rp].first;
            if (a[rp].first < a[rp].second) {
                --rcost;
            }
        }


        res = min(res, lcost + rcost);


        if (lp == n - 1) {
            break;
        }


        while (1) {
            ++lp;
            if (a[lp].first > a[lp].second) {
                ++lcost;
            }
            if (lp == rp) {
                break;
            }
        }
    }

    cout << res << '\n';


    return 0;
}
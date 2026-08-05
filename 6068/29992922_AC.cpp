#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    vector<pi> v(n);
    for (auto &[a,b] : v) cin>>b>>a;

    sort(all(v), greater<pi>());

    int here = -1;
    for (int le=0, ri=1e6; le<=ri;) {
        int mid = (le + ri) / 2;

        auto u = v;

        int T = mid;

        bool ok = 1;

        while (sz(u)) {
            if (T + u.back().second > u.back().first) {
                ok = 0;
                break;
            }
            T += u.back().second;
            u.pop_back();
        }

        if (ok) {
            here = mid;
            le = mid+1;
        }
        else {
            ri = mid-1;
        }
    }

    cout<<here<<'\n';

    return 0;
}
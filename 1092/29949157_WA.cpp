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
    map<int,int> ma1;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        ++ma1[a];
    }

    int m; cin>>m;

    map<int,int> ma2;
    for (int i=1; i<=m; i++) {
        int a; cin>>a;
        ++ma2[a];
    }

    if (ma2.begin()->first > ma1.begin()->first) {
        cout<<-1<<'\n';
        return 0;
    }

    int here = -1;

    for (int le=1, ri=m; le<=ri;) {
        int mid = (le + ri) / 2;

        auto M = ma1;

        for (auto &[_,b] : M) {
            b *= mid;
        }

        bool ok = 1;

        for (auto &[a,b] : ma2) {
            int num = b;

            while (num--) {
                auto it = M.lower_bound(a);
                if (it == M.end()) {
                    ok = 0;
                    break;
                }
                if (it->first - a > 0) {
                    ++M[it->first - a];
                }
                if (--(it->second) == 0) {
                    M.erase(it);
                }
            }

            if (!ok) break;
        }

        if (ok) {
            here = mid;
            ri = mid-1;
        }
        else {
            le = mid+1;
        }
    }

    cout<<here<<'\n';

    return 0;
}
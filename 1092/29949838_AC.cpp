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
    map<int,int,greater<int>> ma;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        ++ma[a];
    }

    int m; cin>>m;
    multiset<int,greater<int>> se;
    for (int i=1; i<=m; i++) {
        int a; cin>>a;
        se.insert(a);
    }


    int here = -1;
    for (int le=1, ri=m; le<=ri;) {
        int mid = (le+ri) / 2;

        auto s = ma;
        auto t = se;
        for (auto &[_,b] : s) {
            b *= mid;
        }

        for (auto &[w, b] : s) {

            int num = b;

            while (num--) {
                auto it = t.lower_bound(w);
                if (it != t.end()) t.erase(it);
            }
        }

        if (sz(t) == 0) {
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
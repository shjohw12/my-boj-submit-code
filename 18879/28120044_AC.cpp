#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

pi A[100100];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i].x>>A[i].y;
    sort(A+1, A+n+1);

    // <value, idx>
    set<pi,greater<pi> > mx;
    // <idx, value>
    set<pi> mn;
    for (int i=1; i<=n; i++) {
        mx.insert(pi(A[i].y, i));
        mn.insert(pi(i, A[i].y));
    }

    int res = 0;
    int mmin = inf;
    while (sz(mn)) {
        auto [val, idx] = *mx.begin();
        if (val < mmin) ++res;
        auto it = mn.begin();
        bool chk = 0;
        while (it != mn.end()) {
            auto [iidx, vval] = *it;
            if (chk==0) {
                mmin = min(mmin, vval);
                it = mn.erase(it);
                mx.erase(pi(vval, iidx));
                assert(sz(mn) == sz(mx));
                if (idx == iidx) chk = 1;
            }
            else {
                if (vval >= mmin) {
                    it = mn.erase(it);
                    mx.erase(pi(vval, iidx));
                    assert(sz(mn) == sz(mx));
                }
                else break;
            }
        }
    }

    cout<<res<<'\n';

    return 0;
}
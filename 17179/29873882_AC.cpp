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

    int n,m,L; cin>>n>>m>>L;
    vector<int> v(m);
    for (auto &i : v) cin>>i;
    sort(all(v));

    while (n--) {
        int a; cin>>a;
        int here = -1;
        for (int le=1, ri=L; le<=ri;) {
            int mid = (le+ri) / 2;
            int cut = a;
            int prv = 0;
            for (auto i : v) {
                if (i - prv >= mid) {
                    prv = i;
                    if (--cut == 0) break;
                }
            }
            if (cut == 0 && L - prv >= mid) {
                here = mid;
                le = mid+1;
            }
            else {
                ri = mid-1;
            }
        }
        assert(~here);
        cout<<here<<'\n';
    }


    return 0;
}
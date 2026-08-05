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
    int mode = 1;

    vector<pi> res;

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=i; j++) {
            res.push_back(pi(mode ? 1 : 2, j));
        }
        mode ^= 1;
    }

    for (int j=1; j<=n; j++) {
        res.push_back(pi(mode ? 1 : 2, j));
    }
    mode ^= 1;

    for (int i=n; i>=2; i--) {
        for (int j=1, k=n-i+1; j<=i; j++, k++) {
            res.push_back(pi(mode ? 1 : 2, k));
        }
        mode ^= 1;
    }

    res.push_back(pi(1, n));

    assert(sz(res) <= 1500000);

    cout<<sz(res)<<'\n';
    for (auto [i,j] : res) cout<<i<<' '<<j<<'\n';


    return 0;
}
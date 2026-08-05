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
    for (auto &[a,b] : v) cin>>a>>b;

    int res = 0;

    int le = inf, ri;

    for (auto [a,b] : v) {
        if (le == inf) {
            le = a, ri = b;
        }
        else {
            if (a >= ri) {
                res += ri - le;
                le = a, ri = b;
            }
            else {
                ri = max(ri, b);
            }
        }
    }

    res += ri - le;

    cout<<res<<'\n';
    
    return 0;
}
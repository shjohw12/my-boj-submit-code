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

    int n,L; cin>>n>>L;
    vector<pi> v(n);
    for (auto &[i,j] : v) {
        cin>>i>>j;
        ++i;
    }
    sort(all(v));

    int res = 0, last = -1;
    for (auto &[i,j] : v) {
        if (j <= last) continue;
        if (last >= i) i = last + 1;
        int x = (j-i+1 + L - 1) / L;
        res += x;
        last = i + x * L - 1;
    }

    cout<<res<<'\n';

    return 0;
}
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
    vector<pi> v;
    for (int i=0; i<n; i++) {
        int st,en; cin>>st>>en;
        v.push_back(pi(st, 1));
        v.push_back(pi(en, 0));
    }

    int res = 0;
    int cur = 0;

    sort(all(v));

    for (auto &[_, b] : v) {
        if (b) {
            res = max(res, ++cur);
        }
        else --cur;
    }

    cout<<res<<'\n';

    return 0;
}
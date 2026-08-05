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

    if (n == 1) {
        cout<<0<<'\n';
        return 0;
    }

    vector<pi> v;

    for (int i=0; i<n; i++) {
        int a; cin>>a;
        while (sz(v) && v.back().first >= a) v.pop_back();
        v.push_back(pi(a, i));
    }

    int x; cin>>x;
    string res;

    int k;
    if (v[0].second == 0) {
        if (x - v[1].first < 0) {
            cout<<0<<'\n';
            return 0;
        }
        k = (x - v[1].first) / v[0].first + 1;
    }
    else {
        k = x / v[0].first;
    }

    while (k) {
        int y = x - (k-1) * v[0].first;

        auto it = lower_bound(all(v), pi(y, inf));
        --it;

        res.push_back('0' + it->second);

        x -= it->first;

        --k;
    }

    cout<<res<<'\n';

    return 0;
}
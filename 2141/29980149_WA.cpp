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

    using P = pair<pi,int>;

    vector<P> v(n);

    for (int i=0; i<n; i++) {
        cin>>v[i].first.first>>v[i].first.second;
        v[i].second = i;
    }

    sort(all(v));

    int sum = 0;

    for (int i=1; i<n; i++) {
        sum += v[i].first.second;
    }

    int cur = 0;

    int rightsum = sum;

    for (int i=1; i<n; i++) {
        cur += (v[i].first.first - v[0].first.first) * sum;
        sum -= v[i].first.second;
    }

    pi res = pi(cur, v[0].first.first);

    int leftsum = 0;

    for (int i=1; i<n; i++) {
        leftsum += v[i-1].first.second;
        rightsum -= v[i].first.second;
        cur += (v[i].first.first - v[i-1].first.first) * ( leftsum +  - (rightsum + v[i].first.second) );
        res = min(res, pi(cur, v[i].first.first));
    }

    cout<<res.second<<'\n';

    return 0;
}
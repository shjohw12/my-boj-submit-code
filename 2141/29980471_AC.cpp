#include<bits/stdc++.h>
#define int lll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using lll = __int128_t;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    long long n; cin>>n;

    vector<pair<ll,ll>> v(n);

    for (int i=0; i<n; i++) {
        cin>>v[i].first>>v[i].second;
    }

    sort(all(v));

    int sum = 0;

    for (int i=1; i<n; i++) {
        sum += v[i].second;
    }

    int mn = 0;

    int rightsum = sum;

    for (int i=1; i<n; i++) {
        mn += (v[i].first - v[i-1].first) * sum;
        sum -= v[i].second;
    }

    ll res = v[0].first;

    int cur = mn;

    int leftsum = 0;

    for (int i=1; i<n; i++) {
        leftsum += v[i-1].second;
        cur += (v[i].first - v[i-1].first) * ( leftsum - rightsum );
        rightsum -= v[i].second;

        if (cur < mn) {
            mn = cur;
            res = v[i].first;
        }
    }

    cout<<res<<'\n';
    return 0;
}
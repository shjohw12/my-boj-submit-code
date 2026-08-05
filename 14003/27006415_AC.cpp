#include<bits/stdc++.h>
#define int long long
#define double long double
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[1001001];
int par[1001001];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    vector<pi> v;
    for (int i=1; i<=n; i++) {
        auto it = lower_bound(all(v), pi(A[i],0));
        if (it == v.end()) {
            v.pb(pi(A[i],i));
            if (sz(v) >= 2) par[i] = v[sz(v)-2].y;
        }
        else {
            *it = pi(A[i],i);
            if (it != v.begin()) {
                --it;
                par[i] = it->y;
            }
        }
    }
    vector<int> res;
    for (int i=v.back().y; i; i=par[i]) {
        res.pb(A[i]);
    }
    reverse(all(res));
    cout<<sz(v)<<'\n';
    for (auto &i : res) cout<<i<<' ';
    cout<<'\n';
    return 0;
}
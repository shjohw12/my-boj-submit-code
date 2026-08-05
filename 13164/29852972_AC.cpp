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

    int n,k; cin>>n>>k;
    vector<int> v(n);
    for (auto &i : v) cin>>i;

    vector<int> u;

    --k;
    k = n-1 - k;

    for (int i=1; i<n; i++) {
        u.push_back(v[i] - v[i-1]);
    }

    sort(all(u));
    int res = accumulate(u.begin(), u.begin() + k, 0LL);

    cout<<res<<'\n';

    return 0;
}
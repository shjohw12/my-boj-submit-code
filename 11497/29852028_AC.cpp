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

    int TC; cin>>TC;
    int n;
    for (int tc=1; tc<=TC; tc++) {
        cin>>n;
        vector<int> v(n);
        for (auto &i : v) cin>>i;
        sort(all(v));
        int res = 0;
        for (int i=0; i<n-2; i++) {
            res = max(res, v[i+2] - v[i]);
        }
        cout<<res<<'\n';
    }
    return 0;
}
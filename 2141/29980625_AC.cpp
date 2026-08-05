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
    int sum = 0;
    for (auto &[a,b] : v) {
        cin>>a>>b;
        sum += b;
    }
    sort(all(v));

    int cur = 0;

    for (int i=0; i<n; i++) {
        cur += v[i].second;

        if (cur >= (sum + 1) / 2) {
            cout<<v[i].first<<'\n';
            return 0;
        }
    }


    return 0;
}
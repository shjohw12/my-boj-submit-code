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

    int n,p,k,d; cin>>n>>p>>k>>d;
    int x = d*(d+1) / 2 + (n-d);
    if (x > p) {
        cout<<"Wrong information"<<'\n';
        return 0;
    }

    vector<int> v(d);
    iota(all(v), 1);
    reverse(all(v));

    v[0] += p - x;

    v.resize(n,1);

    for (auto i : v) cout<<i<<'\n';

    return 0;
}
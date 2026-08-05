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
    vector<int> v(n);
    for (auto &i : v) cin>>i;
    sort(all(v), greater<int>());
    int res = 0;
    int lim = sz(v)/3*3;
    for (int i=0; i<lim; i+=3) {
        res += v[i] + v[i+1];
    }
    if (sz(v)%3 == 1) {
        res += v.back();
    }
    else if (sz(v)%3 == 2) {
        res += v[sz(v)-2] + v.back();
    }
    cout<<res<<'\n';


    return 0;
}
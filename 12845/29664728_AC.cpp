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
    if (n == 0) {
        cout<<0<<'\n';
        return 0;
    }
    vector<int> v(n);
    for (auto &i : v) cin>>i;
    int sum = accumulate(all(v), 0LL), mx = *max_element(all(v));
    if (n == 1) {
        cout<<sum<<'\n';
        return 0;
    }
    cout<<sum + mx*(n-2)<<'\n';


    return 0;
}
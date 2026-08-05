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
    vector<int> v(n); for (auto &i : v) cin>>i;
    int cur = v.back();
    for (int i=n-2; ~i; i--) {
        if (v[i] >= cur) cur = v[i];
        else {
            cur = (cur + v[i] - 1) / v[i] * v[i];
        }
    }
    cout<<cur<<'\n';


    return 0;
}
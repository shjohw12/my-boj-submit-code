#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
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
    sort(all(v));

    vector<int> t;
    for (int i=1; i<n; i++) {
        t.push_back(v[i] - v[i-1]);
    }

    sort(all(t));
    int res = 0;
    for (int i=0; i<n-k; i++) {
        res += t[i];
    }

    cout<<res<<'\n';


    return 0;
}
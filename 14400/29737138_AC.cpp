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
    vector<int> X,Y;
    for (auto &[x,y] : v) {
        cin>>x>>y;
        X.push_back(x);
        Y.push_back(y);
    }
    sort(all(X));
    sort(all(Y));

    int res = 0;

    for (auto &[x,y] : v) {
        res += abs(X[n/2] - x);
        res += abs(Y[n/2] - y);
    }

    cout<<res<<'\n';

    return 0;
}
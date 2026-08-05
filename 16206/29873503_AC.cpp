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

    int n,m; cin>>n>>m;
    vector<int> v,u;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        if (a%10 == 0) v.push_back(a);
        else if (a > 10) u.push_back(a);
    }

    int res = 0;
    sort(all(v));

    for (auto i : v) {
        int cut = i / 10 - 1;
        if (cut > m) {
            cout<<res+m<<'\n';
            return 0;
        }
        res += cut+1;
        m -= cut;
    }

    for (auto i : u) {
        int cut = i / 10;
        if (cut > m) {
            cout<<res+m<<'\n';
            return 0;
        }
        res += cut;
        m -= cut;
    }

    cout<<res<<'\n';

    return 0;
}
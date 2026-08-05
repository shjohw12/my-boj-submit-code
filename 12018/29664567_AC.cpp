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

    vector<int> u;

    for (int i=1; i<=n; i++) {
        int p,l; cin>>p>>l;
        vector<int> v(p);
        for (auto &j : v) cin>>j;
        if (p < l) {
            u.push_back(1);
        }
        else {
            sort(all(v), greater<int>());
            u.push_back(v[l-1]);
        }
    }

    sort(all(u));

    int sum = 0;

    for (int i=0; i<n; i++) {
        if (sum + u[i] > m) {
            cout<<i<<'\n';
            return 0;
        }
        sum += u[i];
    }
    cout<<n<<'\n';


    return 0;
}
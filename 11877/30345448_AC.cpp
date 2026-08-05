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

    int n,x; cin>>n>>x;

    if ((n-1)*(n-2) / 2 < x) {
        cout<<-1<<'\n';
        return 0;
    }

    vector<int> v(1,n),u;

    for (int i=1; i<=n-2; i++) {
        int y = n-1-i;
        if (y > x) u.push_back(i);
        else {
            v.push_back(i);
            x -= y;
        }
    }

    assert(x == 0);

    u.push_back(n-1);
    reverse(all(u));

    v.insert(v.end(), all(u));

    for (auto i : v) cout<<i<<' ';
    cout<<'\n';

    return 0;
}
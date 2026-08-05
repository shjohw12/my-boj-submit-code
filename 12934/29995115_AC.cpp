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

    int x,y; cin>>x>>y;

    int n = sqrt(2*(x + y));

    for (int i=max(n-5, 0LL); i<=n+5; i++) {
        if (i * (i+1) == 2*(x + y)) {
            n = -i;
            break;
        }
    }

    if (n >= 0) {
        cout<<-1<<'\n';
        return 0;
    }

    n = -n;

    int res = 0;

    for (int i=n; i>=1; i--) {
        if (x >= i) {
            ++res;
            x -= i;
        }
    }

    cout<<res<<'\n';

    return 0;
}
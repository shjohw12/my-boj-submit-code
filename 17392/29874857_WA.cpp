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
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        m -= a+1;
    }

    if (m <= 0) {
        cout<<0<<'\n';
    }
    else {
        ++n;

        if (m % n == 0) {
            int x = m/n;
            int res = 0;
            for (int i=1; i<=m; i++) {
                res += x*x;
            }
            cout<<res<<'\n';
            return 0;
        }

        int x = (m + n - 1) / n;
        int k = m * x - n;

        int res = 0;

        for (int i=1; i<=m; i++) {
            if (i <= k) {
                res += (x-1)*(x-1);
            }
            else {
                res += x*x;
            }
        }
        cout<<res<<'\n';
    }



    return 0;
}
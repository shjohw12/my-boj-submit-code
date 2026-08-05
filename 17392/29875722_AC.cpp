#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

inline int f(int x) {
    return x*(x+1)*(2*x+1)/6;
}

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

        swap(n,m);

        int x = n/m;
        int k = m - n + x*m;

        cout<<f(x)*k + f(x+1)*(m-k)<<'\n';
    }



    return 0;
}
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

    int p,q; cin>>p>>q;
    int g = gcd(p,q);
    p/=g, q/=g;

    int A,B; cin>>A>>B;

    int x0; cin>>x0;

    cout<<A*x0 + B<<'\n';

    if (A == 0) {
        cout<<"0 0"<<'\n';
        return 0;
    }

    q *= abs(A);

    g = gcd(p,q);

    p/=g, q/=g;

    if (p > int(1e8) || q > int(1e8)) {
        cout<<"0 0"<<'\n';
        return 0;
    }


    cout<<p<<' '<<q<<'\n';


    return 0;
}
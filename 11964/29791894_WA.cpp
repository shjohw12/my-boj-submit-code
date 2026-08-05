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

    int t,a,b; cin>>t>>a>>b;
    if (b < a) swap(a, b);
    int g = gcd(a,b);
    int q = (t - a) / g;
    int res = a + q*g;

    if (g == 1) {
        cout<<res<<'\n';
        return 0;
    }

    int x = a + a/2;
    q = (t - x) / g;
    res = max(res, x + q*g);

    if (a & 1 && g & 1 && a + g <= t) {
        x = a + (a+1)/2;
        q = (t - x) / g;
        res = max(res, x + q*g);
    }

    cout<<res<<'\n';

    return 0;
}
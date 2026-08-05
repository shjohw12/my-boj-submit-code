#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int gcd(int x, int y) {
    return y ? gcd(y, x%y) : x;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    map<pi,int> mp;
    int res = 0;
    for (int i=1; i<=n; i++) {
        int a,b,c; cin>>a>>b>>c;
        if (a == 0) {
            b = abs(b);
        }
        else if (a < 0) {
            a = -a; b = -b;
        }
        int g = gcd(a, abs(b));
        a/=g; b/=g;
        res += i-1 - (mp[pi(a,b)]++);
    }
    cout<<res<<'\n';
    return 0;
}
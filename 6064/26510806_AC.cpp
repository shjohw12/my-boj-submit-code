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

int eea(int a, int b, int &x, int &y) {
    if (!b) {
        x=1, y=0;
        return a;
    }
    int g = eea(b, a%b, x, y);
    y = x-(x=y)*(a/b);
    return g;
}

int gcd(int a, int b) {
    return b ? gcd(b, a%b) : a;
}


// ax == b (mod m)
// cx == d (mod n)
int crt(int a, int b, int m, int c, int d, int n) {
    int inv,_;
    int g = eea(a,m,inv,_);
    if (b%g) return -1;
    b/=g;
    m/=g;
    b*=inv;

    g = eea(c,n,inv,_);
    if (d%g) return -1;
    d/=g;
    n/=g;
    d*=inv;

    g = eea(m,n,inv,_);
    if (b%g != d%g) return -1;
    m/=g;
    int lcm = n*m;
    return ((m*inv*(d-b) + b)%lcm + lcm)%lcm + 1;
}




signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int m,n,x,y; cin>>m>>n>>x>>y;
        cout<<crt(1,x-1,m,1,y-1,n)<<'\n';
    }
    return 0;
}
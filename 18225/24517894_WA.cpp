#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

int gcd(int x, int y) {
    return y ? gcd(y, x%y) : x;
}

int eea(int a, int b, int &x, int &y) {
    if (!b) {
        x=1, y=0;
        return a;
    }
    int g = eea(b, a%b, x, y);
    y = x-(x=y)*(a/b);
    return g;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int a,b,x,y,p,q; cin>>a>>b>>x>>y>>p>>q;
    int X,Y;
    if (x*q-y*p == 0) {
        int g = gcd(q*a, p*b);
        cout<<(q*a+p*b)/g-1<<'\n';
        return 0;
    }
    int g = eea(q*a, p*b, X, Y);
    if ( (x*q-y*p) % g ) {
        cout<<-1<<'\n';
        return 0;
    }
    X *= (x*q-y*p)/g, Y *= (x*q-y*p)/g;
    int T;
    if (1-X >= 0) T = (1-X)/(p*b/g) + ( (1-X)%(p*b/g) ? 1 : 0 );
    else T = (1-X)/(p*b/g);
    X += T*p*b/g;
    Y = -Y + T*q*a/g;
    cout<<X+Y-2<<'\n';
    return 0;
}
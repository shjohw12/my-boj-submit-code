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
using ll = __int128_t;

int eea(int a, int b, ll &x, ll &y) {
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
    ll X,Y;
    int g = eea(q*a, p*b, X, Y);
    if (x*q-y*p == 0) {
        cout<<(q*a+p*b)/g-1<<'\n';
        return 0;
    }
    if ( (x*q-y*p) % g ) {
        cout<<-1<<'\n';
        return 0;
    }
    X *= (x*q-y*p)/g, Y *= (x*q-y*p)/g;
    ll t;
    if (1-X>=0) t = (1-X+p*b/g-1)/(p*b/g);
    else t = (1-X)/(p*b/g);
    if (1+Y>=0) t = max(t, (1+Y+q*a/g-1)/(q*a/g));
    else t = max(t, (1+Y)/(q*a/g));
    X = X + t*p*b/g;
    Y = -Y + t*q*a/g;
    int res = X+Y-1;
    cout<<res<<'\n';
    return 0;
}
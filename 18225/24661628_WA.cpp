#include<bits/stdc++.h>
#define int __int128_t
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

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
    long long t1,t2,t3,t4,t5,t6; cin>>t1>>t2>>t3>>t4>>t5>>t6;
    int a=t1,b=t2,x=t3,y=t4,p=t5,q=t6;
    int X,Y;
    int g = eea(q*a, p*b, X, Y);
    if (x*q-y*p == 0) {
        long long res = (q*a+p*b)/g-1;
        cout<<res<<'\n';
        return 0;
    }
    if ( (x*q-y*p) % g ) {
        cout<<-1<<'\n';
        return 0;
    }
    X *= (x*q-y*p)/g, Y *= (x*q-y*p)/g;
    int lcm = a*q*b*p/g;
    int aqx = (( ((x*q-y*p)%lcm+lcm)%lcm-b*p*Y )%lcm+lcm)%lcm;
    if (aqx == 0) aqx = lcm;
    int xx = aqx/(a*q);
    int yy = a*q*xx-x*q+y*p/(b*p);
    long long res = xx-yy-1;
    cout<<res<<'\n';
    return 0;
}
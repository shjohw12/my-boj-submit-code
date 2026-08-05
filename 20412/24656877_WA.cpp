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
    long long t1,t2,t3,t4; cin>>t1>>t2>>t3>>t4;
    int m=t1, S=t2, x1=t3, x2=t4;
    if (x1==x2) {
        cout<<0<<' '<<(long long)(x1)<<'\n';
        return 0;
    }
    int p,q;
    if (S>x1) {
        p = S-x1;
        q = (x1-x2+m)%m;
    }
    else {
        p = x1-S;
        q = (x2-x1+m)%m;
    }
    int x,y;
    int g = eea(p, m, x, y);
    assert(q%g==0);
    x *= q/g, y *= q/g;
    int lcm = p*m/g;
    int a = ((m*y+q)%lcm+lcm)%lcm/p;
    int c = ((x1-a*S%m)%m+m)%m;
    cout<<(long long)(a)<<' '<<(long long)(c)<<'\n';
    return 0;
}
#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

ll a, b, s0=1, s1=0, t0=0, t1=1;
void eea(void) {
    while (b) {
        // ll q=a/b+(a%b<0?(b<0?1:-1):0), tmp=a;
        ll q=a/b, tmp=a;
        a=b, b=tmp-b*q;
        tmp=s0;
        s0=s1, s1=tmp-q*s1;
        tmp=t0;
        t0=t1, t1=tmp-q*t1;
    }
}

int main() {
    ll n,m,x,y,p,q; scanf("%lld%lld%lld%lld%lld%lld",&n,&m,&x,&y,&p,&q);
    ll c = q*x-p*q;
    if (!c) {
        ll g = __gcd(q*n, p*m);
        printf("%lld\n", q*n/g+p*m/g-1);
        return 0;
    }
    a=q*n, b=-p*m; eea();
    if (c%a) {
        printf("-1");
        return 0;
    }
    s0*=c/a, t0*=c/a;
    if (s0<=0 || t0<=0) {
        printf("-1");
        return 0;
    }
    printf("%lld\n",s0+t0-1);
    return 0;
}
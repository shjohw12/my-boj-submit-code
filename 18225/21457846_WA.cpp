#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;

pll EEA(ll a, ll b) {
    ll s0=1, s1=0, t0=0, t1=1;
    while (b) {
        ll q=a/b, tmp=a;
        a=b, b=tmp-b*q;
        tmp=s0;
        s0=s1, s1=tmp-q*s1;
        tmp=t0;
        t0=t1, t1=tmp-q*t1;
    }
    return {s1, t1};
}

int main() {
    ll ga,se,x,y,p,q;
    scanf("%lld%lld%lld%lld%lld%lld",&ga,&se,&x,&y,&p,&q);
    ll g = __gcd(ga*q, -(se*p)), c = -p*y+q*x;
    if (c % g) {
        printf("-1");
        return 0;
    }
    pll pp = EEA(ga*q, -(se*p));
    if (pp.first <= 0 || pp.second <= 0) {
        printf("-1");
        return 0;
    }
    if (!c) {
        printf("%lld", pp.first+pp.second-1);
        return 0;
    }
    if (!((ga*q)*pp.first-(se*p)*pp.second)) {
        printf("%lld", abs((ga*q)/g) + abs(-(se*p)/g)-1);
        return 0;
    }
    ll qo = c / ((ga*q)*pp.first-(se*p)*pp.second);
    pp.first*=qo, pp.second*=qo;
    printf("%lld", pp.first+pp.second-1);
    return 0;
}
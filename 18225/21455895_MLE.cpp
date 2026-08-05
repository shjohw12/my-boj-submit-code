#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

set <ll> s;
int main() {
    ll ga,se,x,y,p,q;
    scanf("%lld%lld%lld%lld%lld%lld",&ga,&se,&x,&y,&p,&q);
    ll l = 1, k = 1;
    for (int i=1;; i++) {
        ll cur = p*se*l-q*ga*k-p*y+q*x;
        if (!cur) {
            printf("%d", i);
            return 0;
        }
        if (s.count(cur)) {
            printf("-1");
            return 0;
        }
        s.insert(cur);
        if (cur > 0) k++;
        else l++;
    }
    return 0;
}
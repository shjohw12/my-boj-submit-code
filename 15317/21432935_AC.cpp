#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

vector <ll> c,s;
int main() {
    ll n,m,x;
    scanf("%lld%lld%lld",&n,&m,&x);
    for (int i=1; i<=n; i++) {
        ll a;
        scanf("%lld",&a);
        c.pb(a);
    }
    for (int i=1; i<=m; i++) {
        ll a;
        scanf("%lld", &a);
        s.pb(a);
    }
    sort(c.begin(), c.end());
    sort(s.begin(), s.end());
    int le = 0, ri = min(n,m), res;
    while (le <= ri) {
        int mid=(le+ri)/2;
        ll cur = 0;
        for (int i=0; i<mid; i++) {
            ll tmp = s[s.size()-mid+i] - c[i];
            if (tmp < 0) cur += -tmp;
        }
        if (cur <= x) {
            le = mid+1;
            res = mid;
        }
        else ri = mid-1;
    }
    printf("%d\n", res);
    return 0;
}
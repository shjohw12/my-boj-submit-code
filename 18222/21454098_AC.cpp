#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

int f(int i, ll j) {
    if (!i) return 0;
    if (j > (1LL<<(i-1))) {
        return f(i-1, j-(1LL<<(i-1)))^1;
    }
    else return f(i-1, j);
}

int main() {
    ll n; scanf("%lld",&n);
    for (ll i=0, p=1;;i++,p<<=1) {
        if (p >= n) {
           printf("%d", f(i, n));
           return 0;
        }
    }
    return 0;
}
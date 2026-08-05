#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e7+5;

bool notPrime[nmax];
int main() {
    ll a, b;
    scanf("%lld%lld", &a,&b);
    for (int i = 4; i < nmax; i += 2) {
        notPrime[i] = true;
    }
    ll res = 0;
    for (ll i = 4; i <= b; i *= 2) {
        if (i >= a) res++;
    }
    for (ll i = 3; i < nmax; i += 2) {
        if (!notPrime[i]) {
            for (ll j = i*i; j < nmax; j += i*2) {
                notPrime[j] = true;
            }
            for (ll j = i*i; j <= b; j *= i) {
                if (j >= a) res++;
                if (LLONG_MAX / i < j) break;
            }
        }
    }
    printf("%lld", res);
    return 0;
}
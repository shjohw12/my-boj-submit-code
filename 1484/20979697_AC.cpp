#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 5e4+5;

int main() {
    ll n;
    scanf("%lld", &n);
    ll lim = n/2+1;
    ll le = 1, ri = 1, val = 0;
    bool imp = true;
    while (ri <= lim) {
        val = ri*ri - le*le;
        if (val == n) {
            printf("%lld\n", ri++);
            imp = false;
        }
        else if (val > n) le++;
        else ri++;
    }
    if (imp) printf("-1");
    return 0;
}
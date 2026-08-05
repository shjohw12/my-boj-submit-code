#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

int main() {
    ll n;
    scanf("%lld", &n);
    ll sm = 0, bg = 0;
    int cnt = 0;
    for (int i=0; i<63; i++) {
        if (!(n & (1LL<<i))) {
            if ((!sm) && (n & (1LL<<(i+1)))) {
                sm = n;
                sm ^= (1LL<<i);
                sm ^= (1LL<<(i+1));
                for (int j=i-1; j>=i-cnt; j--) {
                    if (!(sm & (1LL<<j))) sm ^= (1LL<<j);
                }
                for (int j=i-cnt-1; j>=0; j--) {
                    if (sm & (1LL<<j)) sm ^= (1LL<<j);
                }
            }
            if ((!bg) && (i > 0) && (n & (1LL<<(i-1)))) {
                bg = n;
                bg ^= (1LL<<i);
                bg ^= (1LL<<(i-1));
                for (int j=0; j<cnt-1; j++) {
                    if (!(bg & (1LL<<j))) bg ^= (1LL<<j);
                }
                for (int j=cnt-1; j<i; j++) {
                    if (bg & (1LL<<j)) bg ^= (1LL<<j);
                }
            }
        }
        else cnt++;
        if (sm && bg) break;
    }
    printf("%lld %lld\n", sm, bg);
    return 0;
}
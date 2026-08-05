#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;
const ll R = 1e9+7;

ll pw[1001][31];
int main() {
    int n; scanf("%d", &n);
    for (int i=2; i<=1000; i++) pw[i][0] = 1;
    for (int i=1; i<=30; i++) {
        for (int j=2; j<=1000; j++) {
            pw[j][i] = pw[j][i-1]*j%R;
        }
    }
    ll res = 0;
    while (n--) {
        int x, k;
        scanf("%d%d", &x,&k);
        for (int i=0; i<=30; i++) {
            if (k & (1<<i)) res=(res+pw[x][i])%R;
        }
    }
    printf("%lld\n", res);
    return 0;
}
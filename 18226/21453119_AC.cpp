#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e6+5;
const ll R = 1e9+7;

int last[N], empty[N];
bitset<N> bs, have;
ll fact[N], inv[N];

ll comb(int n, int r) {
    return fact[n]*inv[n-r]%R*inv[r]%R;
}


int main() {
    int n,m;
    scanf("%d%d",&n,&m);
    fact[0] = fact[1] = inv[0] = inv[1] = 1;
    for (int i=2; i<=n; i++) {
        fact[i] = fact[i-1]*i%R;
        inv[i] = (-(R/i)*inv[R%i])%R;
    }
    for (int i=2; i<=n; i++) {
        inv[i] = inv[i-1]*((inv[i]+R)%R)%R;
    }
    int able = n;
    for (int i=1; i<=m; i++) {
        int a,b;
        scanf("%d%d",&a,&b);
        if ((empty[i]=b) < empty[i-1]) {
            printf("0");
            return 0;
        }
        if (!bs[a]) {
            bs[a] = true;
            able--;
        }
        last[a] = i;
    }
    for (int i=1; i<=n; i++) {
        if (last[i]) have[last[i]] = true;
    }
    ll res = 1;
    for (int i=1; i<=m; i++) {
        int dif = empty[i] - empty[i-1];
        if (dif > 0) {
            if (dif > able) {
                printf("0");
                return 0;
            }
            res=res*comb(able, dif)%R;
            able -= dif;
        }
        if (have[i]) able++;
    }
    printf("%lld\n", res);
    return 0;
}
#include <bits/stdc++.h>
#define pb push_back
#define fi first
#define se second
using namespace std;
using ll = long long;
using pii = pair <int, int>;
using pll = pair <ll, ll>;

const int N = 2e5+5;

int A[N];
ll sum[N];

int main() {
    int n,k; scanf("%d%d", &n, &k);
    for (int i=1; i<=n; i++) scanf("%d", A+i);
    for (int i=1; i<=n; i++) sum[i] = sum[i-1]+A[i];
    map <ll, ll> m;
    for (int i=0; i<=n; i++) {
        m[sum[i]-1LL*i*k]++;
    }
    ll res = 0;
    for (const pll &p : m) {
        res += p.se*(p.se-1)/2;
    }
    printf("%lld\n", res);
    return 0;
}
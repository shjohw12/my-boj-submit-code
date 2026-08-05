#include <bits/stdc++.h>
#define pb push_back
#define fi first
#define se second
using namespace std;
using ll = long long;
using pii = pair <int, int>;
using pll = pair <ll, ll>;

const int N = 2e4+5;
const ll inf = 1e18;

ll A[N], sum[N];

int main() {
    int n; scanf("%d", &n);
    for (int i=1; i<=n; i++) {
        int a; scanf("%d", &a);
        A[a]++;
    }
    for (int i=1; i<=10000; i++) {
        ll cur = A[i];
        A[i] = A[i-1] + cur;
        sum[i] = sum[i-1] + i*cur;
    }
    ll dif1 = inf, dif2 = inf;
    int res1, res2;
    for (int i=1; i<=10000; i++) {
        ll cur = i*A[i]-sum[i]*2+sum[10000]-(n-A[i])*i;
        if (cur < dif1) {
            res1 = i;
            dif1 = cur;
        }
        cur = -2*i*sum[10000]+1LL*i*i*n;
        if (cur < dif2) {
            res2 = i;
            dif2 = cur;
        }
    }
    printf("%d %d\n", res1, res2);
    return 0;
}
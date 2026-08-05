#include <bits/stdc++.h>
#define pb push_back
#define fi first
#define se second
using namespace std;
using ll = long long;
using pii = pair <int, int>;
using pll = pair <ll, ll>;

const int N = 2e5+5;
const ll inf = 1e18;

ll A[N];

int main() {
    int n; scanf("%d", &n);
    for (int i=1; i<=n; i++) scanf("%lld", A+i);
    sort(A+1, A+n+1);
    A[0] = -inf, A[n+1] = inf;
    ll res = inf; int a, b;
    for (int i=1; i<=n; i++) {
        int idx = lower_bound(A+1, A+n+1, -A[i]) - A;
        if (abs(A[idx]+A[i]) < res && idx!=i) {
            res = abs(A[idx]+A[i]);
            a = min(A[idx], A[i]), b = max(A[idx], A[i]);
        }
        if (abs(A[idx-1]+A[i]) < res && idx-1!=i) {
            res = abs(A[idx-1]+A[i]);
            a = min(A[idx-1], A[i]), b = max(A[idx-1], A[i]);
        }
    }
    printf("%d %d\n", a, b);
    return 0;
}
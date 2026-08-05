#include <bits/stdc++.h>
#define pb push_back
#define fi first
#define se second
using namespace std;
using ll = long long;
using pii = pair <int, int>;
using pll = pair <ll, ll>;

const int N = 5005;
const ll inf = 1e18;

ll A[N];

int main() {
    int n; scanf("%d", &n);
    for (int i=1; i<=n; i++) scanf("%lld", A+i);
    sort(A+1, A+n+1);
    ll res = A[n+1] = inf;
    int a,b,c;

    for (int i=1; i<n-1; i++) {
        for (int j=i+1; j<n; j++) {
            int idx = lower_bound(A+j+1, A+n+1, -A[i]-A[j]) - A;
            if (abs(A[idx]+A[i]+A[j]) < res) {
                res = abs(A[idx]+A[i]+A[j]);
                ll tmp[3] = {A[i], A[j], A[idx]};
                sort(tmp, tmp+3);
                a=tmp[0], b=tmp[1], c=tmp[2];
            }
            if (abs(A[idx-1]+A[i]+A[j]) < res && j < idx-1) {
                res = abs(A[idx-1]+A[i]+A[j]);
                ll tmp[3] = {A[i], A[j], A[idx-1]};
                sort(tmp, tmp+3);
                a=tmp[0], b=tmp[1], c=tmp[2];
            }
        }
    }
    printf("%d %d %d\n", a, b, c);
    return 0;
}
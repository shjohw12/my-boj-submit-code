#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define fi first
#define se second
#define Swap(x, y, Type) { \
    Type Tmp = (x); \
    (x) = (y); \
    (y) = Tmp; \
}
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 1e5+5;

int n;
int A[nsize];
int sum[nsize];
int revsum[nsize];

int dp(int i, int* p) {
    if (i == n-1) return *p = A[i];
    int next = dp(i+1, p+1);
    return *p = A[i] + (next > 0 ? next : 0);
}

int main() {
    scanf(" %d", &n);
    for (int i = 0; i < n; i++) scanf(" %d", A+i);
    dp(0, sum);
    reverse(A, A+n);
    dp(0, revsum);
    reverse(revsum, revsum+n);
    reverse(A, A+n);
    int res = max(sum[0], revsum[n-1]);
    for (int i = 1; i < n-1; i++) {
        res = max(res, max(sum[i], sum[i+1]) + (revsum[i-1] > 0 ? revsum[i-1] : 0));
    }
    printf("%d\n", res);
    return 0;
}
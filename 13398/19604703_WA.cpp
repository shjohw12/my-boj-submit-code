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
    int res = (n < 2) ? sum[0] : max(sum[0], sum[1]);
    for (int i = 1; i < n; i++) {
        if (A[i] > 0) {
            if (revsum[i-1] > 0) res = max(res, sum[i] + revsum[i-1]);
            else res = max(res, sum[i]);
        }
        else {
            if (revsum[i-1] > 0) res = max(res, sum[i+1] + revsum[i-1]);
            else res = max(res, sum[i+1]);
        }
    }
    printf("%d\n", res);
    return 0;
}
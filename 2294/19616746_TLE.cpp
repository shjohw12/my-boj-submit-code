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
const int nsize = 1e4+1;
const int Max = 2e9;

int n;
int A[101];
unsigned dp[101][nsize];

unsigned f(int idx, int sum, int num) {
    if (sum == 0) return num;
    if (idx == n) return -1;
    if (dp[idx][sum]) return dp[idx][sum];
    unsigned res = -1;
    for (int i = 0;; i++) {
        if (A[idx] * i > sum) break;
        res = min(res, f(idx+1, sum-A[idx]*i, num+i));
    }
    return dp[idx][sum] = res;
}

int main() {
    int k;
    scanf("%d %d", &n, &k);
    for (int i = 0; i < n; i++) scanf(" %d", A+i);
    sort(A, A+n);
    printf("%d", f(0, k, 0));
    return 0;
}
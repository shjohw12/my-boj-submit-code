#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define Swap(x, y, Type) { \
    Type Tmp = (x); \
    (x) = (y); \
    (y) = Tmp; \
}
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 101;
const int wsize = 1e5+1;

int n, k;
pii A[nsize];
int dp[nsize][wsize];

int f(int idx, int w, int v) {
    if (dp[idx][w]) return dp[idx][w];
    if (w > k) return 0;
    if (idx == n || w == k) return dp[idx][w] = v;
    int res = max(f(idx + 1, w, v), f(idx + 1, w + A[idx].first, v + A[idx].second));
    return dp[idx][w] = res;
}

int main() {
    scanf("%d %d", &n, &k);
    for (int i = 0; i < n; i++) {
        int w, v;
        scanf(" %d %d", &w, &v);
        A[i] = {w, v};
    }
    sort(A, A+n, [&](pii p1, pii p2) {
        return p1.first < p2.first;
    });
    if (A[0].first <= k) printf("%d\n", f(0, 0, 0));
    else printf("0\n");
    return 0;
}
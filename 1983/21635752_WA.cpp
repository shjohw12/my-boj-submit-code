#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e6+5, inf = 1e9;

vector <int> A, B;
int n, dp[405][405];

int f(int idx, int bidx) {
    if (n-idx < B.size()-bidx) return -inf;
    if (idx == n) return 0;
    if (dp[idx][bidx] > -inf) return dp[idx][bidx];
    return dp[idx][bidx] = max(f(idx+1, bidx), (bidx < B.size()) ? f(idx+1, bidx+1) + A[idx]*B[bidx] : -inf);
}

int main() {
    scanf("%d", &n);
    for (int i=0; i<n; i++) {
        int a; scanf("%d", &a);
        if (a) A.pb(a);
    }
    int cnt = n-A.size();
    while (cnt--) A.pb(0);
    for (int i=0; i<n; i++) {
        int a; scanf("%d", &a);
        if (a) B.pb(a);
    }
    for (int i=0; i<n; i++) {
        for (int j=0; j<n; j++) dp[i][j] = -inf;
    }
    printf("%d\n", f(0, 0));
    return 0;
}
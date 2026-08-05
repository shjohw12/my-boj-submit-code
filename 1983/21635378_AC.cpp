#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e6+5, inf = 1e9;

vector <int> A,B;
int n, dp[405][405][405];

int f(int idx, int a, int b) {
    if (a > n-A.size() || b > n-B.size()) return -inf;
    if (idx == n) return 0;
    if (dp[idx][a][b] > -inf) return dp[idx][a][b];
    int ret = -inf;
    ret = max(ret, f(idx+1, a+1, b));
    ret = max(ret, f(idx+1, a, b+1));
    ret = max(ret, f(idx+1, a+1, b+1));
    if (idx-a < A.size() && idx-b < B.size())  ret = max(ret, f(idx+1, a, b) + A[idx-a]*B[idx-b]);
    return dp[idx][a][b] = ret;
}


int main() {
    scanf("%d", &n);
    for (int i=0; i<n; i++) {
        int a; scanf("%d",&a);
        if (a) A.pb(a);
    }
    for (int i=0; i<n; i++) {
        int a; scanf("%d",&a);
        if (a) B.pb(a);
    }
    for (int i=0; i<=n; i++) {
        for (int j=0; j<=n; j++) {
            for (int k=0; k<=n; k++) dp[i][j][k] = -inf;
        }
    }
    printf("%d\n", f(0, 0, 0));
    return 0;
}
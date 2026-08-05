#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

int A[25][305], dp[25][305], par[25][305];
int main() {
    int n,m;
    scanf("%d%d", &n,&m);
    for (int i=1; i<=n; i++) {
        int a; scanf("%d", &a);
        for (int j=1; j<=m; j++) {
            scanf("%d", &a);
            A[j][i] = a;
        }
    }
    for (int i=1; i<=n; i++) dp[1][i] = A[1][i];
    for (int i=2; i<=m; i++) {
        for (int j=1; j<=n; j++) {
            for (int k=0; k<=j; k++) {
                if (dp[i][j] < A[i][k] + dp[i-1][j-k]) {
                    dp[i][j] = A[i][k] + dp[i-1][j-k];
                    par[i][j] = j-k;
                }
            }
        }
    }
    printf("%d\n", dp[m][n]);
    int cur = n;
    stack <int> res;
    for (int i=m; i>=1; i--) {
        res.push(cur-par[i][cur]);
        cur = par[i][cur];
    }
    while (res.size()) {
        printf("%d ", res.top());
        res.pop();
    }
    return 0;
}
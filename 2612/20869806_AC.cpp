#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e3+5;

int dp[N][N];
pii par[N][N];
char s1[N], s2[N];
int l1, l2;
int main() {
    scanf("%d %s %d %s", &l1, s1+1, &l2, s2+1);
    pii maxp;
    int maxv = 0;
    for (int i=1; i<=l1; i++) dp[i][0] = -2*i;
    for (int i=1; i<=l2; i++) dp[0][i] = -2*i;
    for (int i=1; i<=l1; i++) {
        for (int j=1; j<=l2; j++) {
            int a = dp[i-1][j-1] + ((s1[i] == s2[j]) ? 3 : -2),
            b = dp[i-1][j] - 2, c = dp[i][j-1] - 2, d = (s1[i] == s2[j]) ? 3 : -2;
            int M = dp[i][j] = (max(max(a,b), max(c,d)));
            if (a == M) par[i][j] = {i-1,j-1};
            else if (b == M) par[i][j] = {i-1,j};
            else if (c == M) par[i][j] = {i,j-1};
            if (M > maxv) {
                maxv = M;
                maxp = {i,j};
            }
        }
    }
    printf("%d\n", maxv);
    int ri1 = maxp.fi, ri2 = maxp.se, le1, le2;
    while (1) {
        if (par[maxp.fi][maxp.se] == make_pair(0, 0)) break;
        maxp = par[maxp.fi][maxp.se];
    }
    le1 = maxp.fi, le2 = maxp.se;
    for (int i=le1; i<=ri1; i++) putchar(s1[i]);
    printf("\n");
    for (int i=le2; i<=ri2; i++) putchar(s2[i]);
    return 0;
}
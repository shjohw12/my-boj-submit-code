#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <pii, int> pp;
const int N = 2e5+5;

int A[55][55], dp[55][55];
queue <pp> q;
int main() {
    int n; scanf("%d", &n);
    for (int i=0; i<=n+1; i++) {
        for (int j=0; j<=n+1; j++) A[i][j] = 2;
    }
    for (int i=1; i<=n; i++) {
        getchar();
        for (int j=1; j<=n; j++) {
            A[i][j] = (getchar() == '0') ? 0 : 1;
            dp[i][j] = 2500;
        }
    }
    dp[1][1] = 0;
    q.push({{1,1},0});
    int res = 2500;
    while (q.size()) {
        pp cur = q.front();
        int r = cur.fi.fi, c = cur.fi.se;
        q.pop();
        for (int k=0; k<4; k++) {
            int nr = r + "1102"[k]-'1', nc = c + "0211"[k]-'1';
            if (A[nr][nc] <= 1) {
                if (dp[nr][nc] > cur.se + (A[nr][nc] ? 0 : 1)) {
                    q.push({{nr,nc}, dp[nr][nc] = cur.se + (A[nr][nc] ? 0 : 1)});
                }
            }
        }
    }
    printf("%d\n", dp[n][n]);
    return 0;
}
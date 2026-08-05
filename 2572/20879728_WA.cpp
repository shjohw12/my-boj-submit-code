#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <int, char> pic;
const int N = 1005;
const int M = 505;

char A[N];
vector <pic> adj[N];
int dp[N][M];
int main() {
    int n;
    cin >> n;
    for (int i=1; i<=n; i++) cin >> A[i];
    int m, k;
    cin >> m >> k;
    while (k--) {
        int a, b;
        char c;
        cin >> a >> b >> c;
        adj[a].pb({b, c});
        adj[b].pb({a, c});
    }
    memset(dp, -1, sizeof(dp));
    for (int i=1; i<=m; i++) {
        for (pic next : adj[i]) {
            dp[n][i] = max(dp[n][i], (next.se == A[n]) ? 10 : 0);
        }
    }
    for (int i=n-1; i>=1; i--) {
        for (int j=1; j<=m; j++) {
            for (pic next : adj[j]) {
                dp[i][j] = max(dp[i][j], dp[i+1][next.fi] + ((A[i] == next.se) ? 10 : 0));
            }
        }
    }
    printf("%d\n", dp[1][1]);
    return 0;
}
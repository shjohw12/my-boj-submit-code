#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e4+5;

int st[N], en[N], dp[N][10];
int main() {
    int n;
    scanf("%d", &n);
    getchar();
    for (int i=1; i<=n; i++) st[i] = getchar() - '0';
    getchar();
    for (int i=1; i<=n; i++) en[i] = getchar() - '0';
    for (int i=0; i<10; i++) {
        int cur = st[n] + i;
        if (cur >= 10) cur -= 10;
        int left = en[n] - cur, right = cur - en[n];
        if (left < 0) left += 10; if (right < 0) right += 10;
        dp[n][i] = min(left, right);
    }
    for (int i=n-1; i>=1; i--) {
        for (int j=0; j<10; j++) {
            int cur = st[i] + j;
            if (cur >= 10) cur -= 10;
            int left = en[i] - cur, right = cur - en[i];
            if (left < 0) left += 10; if (right < 0) right += 10;
            dp[i][j] = min(left + dp[i+1][j+left >= 10 ? j+left-10 : j+left],
            right + dp[i+1][j]);
        }
    }
    printf("%d\n", dp[1][0]);
    return 0;
}
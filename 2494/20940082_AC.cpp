#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef long double ld;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e4+5;

int st[N], en[N], dp[N][10], rot[N][10];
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
        if (left <= right) {
            dp[n][i] = rot[n][i] = left;
        }
        else {
            dp[n][i] = right;
            rot[n][i] = -right;
        }
    }
    for (int i=n-1; i>=1; i--) {
        for (int j=0; j<10; j++) {
            int cur = st[i] + j;
            if (cur >= 10) cur -= 10;
            int left = en[i] - cur, right = cur - en[i];
            if (left < 0) left += 10; if (right < 0) right += 10;
            int le = left + dp[i+1][j+left >= 10 ? j+left-10 : j+left],
            ri = right + dp[i+1][j];
            if (le <= ri) {
                dp[i][j] = le;
                rot[i][j] = left;
            }
            else {
                dp[i][j] = ri;
                rot[i][j] = -right;
            }
        }
    }
    printf("%d\n", dp[1][0]);
    printf("1 %d\n", rot[1][0]);
    int cur = rot[1][0] > 0 ? rot[1][0] : 0;
    for (int i=2; i<=n; i++) {
        printf("%d %d\n", i, rot[i][cur]);
        if (rot[i][cur] > 0) cur += rot[i][cur];
        if (cur >= 10) cur -= 10;
    }
    return 0;
}
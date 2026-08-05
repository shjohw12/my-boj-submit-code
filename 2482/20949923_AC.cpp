#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e3+5;
const int R = 1e9+3;

int n, k;
int dp[N][N][2][2];

int f(int i, int cnt, bool color, bool ff) {
    if (cnt > k || k-cnt > n-i) return 0;
    if (i == n) {
        if (color && ff) return 0;
        if (cnt < k) return 0;
        return 1;
    }
    if (dp[i][cnt][color][ff] >= 0) return dp[i][cnt][color][ff];
    int ret = 0;
    if (color) ret = f(i+1, cnt, false, ff);
    else ret = (f(i+1, cnt+1, true, ff) + f(i+1, cnt, false, ff)) % R;
    return dp[i][cnt][color][ff] = ret;
}

int main() {
    scanf("%d%d", &n,&k);
    memset(dp, -1, sizeof(dp));
    printf("%d\n", (f(1, 0, false, false) + f(1, 1, true, true)) % R);
    return 0;
}
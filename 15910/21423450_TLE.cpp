#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e5+5;
const string ana = "ANA", na = "NA", ban = "BANANA";

char str[N];
int dp[N], n;

int f(int idx) {
    if (n-idx<5) return n;
    if (dp[idx] >= 0) return dp[idx];
    int ret = n, cnt = 0;
    for (int i=idx; i<=n-5; i++) {
        if (str[i] != 'B') cnt++;
        ret = min(ret, cnt+f(i+1));
        int cnt2 = 0, curidx = i+1;
        for (int j=0; j<3; j++) {
            if (str[curidx+j] != ana[j]) cnt2++;
        }
        int cnt3 = 0;
        curidx += 3;
        while (1) {
            for (int j=0; j<2; j++) {
                if (str[curidx+j] != na[j]) cnt3++;
                ret = min(ret, cnt+cnt2+cnt3+f(curidx+=2));
            }
            if (curidx >= n) break;
        }
    }
    return dp[idx] = ret;
}

int main() {
    scanf("%s", str+1);
    n = strlen(str+1);
    memset(dp, -1, sizeof(dp));
    int cnt = 0;
    for (int i=0; i<6; i++) {
        if (str[n-5+i] != ban[i]) cnt++;
    }
    dp[n-5] = cnt;
    printf("%d\n", f(1));
    return 0;
}
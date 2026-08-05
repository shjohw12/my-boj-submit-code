#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

char str[26][N];
int dp[26][N];
int main() {
    int n,m,k;
    scanf("%d%d%d",&n,&m,&k);
    for (int i=0; i<k; i++) {
        scanf("%s", str[i]+1);
    }
    for (int i=0; i<k; i++) {
        for (int j=1; j<=m; j++) {
            if (str[i][j] == 'U') dp[i][j] = j;
            else dp[i][j] = dp[i][j-1];
        }
    }
    string s;
    cin >> s;
    int lp = dp[s.back()-'A'][m-1]+1, rp = m;
    ll res = rp-lp+1;
    for (int i=s.size()-2; i>=0; i--) {
        int idx = s[i]-'A';
        if (dp[idx][rp] < lp) break;
        rp = dp[idx][rp];
        lp = dp[idx][lp-1]+1;
        res += rp-lp+1;
    }
    printf("%lld\n", res);
    return 0;
}
#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 45;

int n;
char s[N];
ll dp[N];

ll f(int i) {
    if (i < n && (!(s[i]-'0'))) return 0;
    if (i >= n-1) return 1;
    if (dp[i]) return dp[i];
    if (s[i]-'0' <= 3 && (!(s[i+1]-'0'))) return dp[i] = f(i+2);
    if (s[i]-'0' <= 2 || (s[i]-'0' == 3 && s[i+1]-'0' <= 4)) return dp[i] = f(i+1) + f(i+2);
    return dp[i] = f(i+1);
}

int main() {
    scanf("%s", s);
    n = strlen(s);
    printf("%lld", f(0));
    return 0;
}
#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

int dp1[25], dp2[25];
int main() {
    int n;
    scanf("%d", &n);
    dp2[5] = 2;
    dp2[9] = 8;
    for (int i=11; i<=22; i+=2) dp2[i] = dp2[i-2]*4;
    for (int i=6; i<=22; i++) {
        dp1[i] = dp1[i-1]*2 + dp2[i-1];
    }
    printf("%d\n", dp1[n]+dp2[n]);
    return 0;
}
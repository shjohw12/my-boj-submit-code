#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;
const int bias = 1e4;

bitset<20001> dp[101];
int n, A[101], sw[101];

bool f(int idx, int k) {
    if (dp[idx][k+bias]) return false;
    if (idx == n) {
        if (abs(k) != A[n]) return !(dp[n][k+bias] = true);
        if (k < 0) sw[n] = (sw[n-1] & 1) ? sw[n-1] : sw[n-1] + 1;
        else sw[n] = (sw[n-1] & 1) ? sw[n-1] + 1 : sw[n-1];
        return true;
    }
    sw[idx] = sw[idx-1];
    if (f(idx+1, k+((sw[idx-1] & 1) ? A[idx] : -A[idx]))) return true;
    sw[idx]++;
    if (f(idx+1, k+((sw[idx-1] & 1) ? -A[idx] : A[idx]))) return true;
    return !(dp[idx][k+bias] = true);
}

int main() {
    int k; scanf("%d%d",&n,&k);
    if (n==1) return 0;
    if (n==2) {
        printf("1");
        return 0;
    }
    sw[1] = 0, sw[2] = 1;
    for (int i=1; i<=n; i++) scanf("%d", A+i);
    f(3, k+A[2]-A[1]);
    for (int i=n; i>=2;) {
        if (sw[i] == sw[i-1]+1) {
            printf("%d\n", --i);
        }
        else {
            for (int j=i-2; j>=1; j--) {
                if (sw[j] + 1 == sw[i]) {
                    int cnt = i-j;
                    while (cnt--) printf("%d\n", j);
                    i=j;
                    break;
                }
            }
        }
    }
    return 0;
}
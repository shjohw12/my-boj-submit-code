#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e6+5;

int sum[155][155], mmax[155];
bitset <1200000> bs[155];
int main() {
    int n,k; scanf("%d", &n);
    for (int i=1; i<=n; i++) scanf("%d", &sum[i][i]);
    scanf("%d", &k);
    for (int i=1; i<=n; i++) {
        for (int j=i+1; j<=n; j++) sum[i][j] = sum[i][j-1]*2 + sum[j][j] - sum[i][j-2];
    }
    bs[0][0] = true;
    for (int i=1; i<=n; i++) {
        for (int k=0; k<=mmax[i-1]; k++) {
            if (bs[i-1][k]) bs[i][k] = true;
        }
        for (int j=i-1; j>=1; j--) {
            for (int k=0; k<=mmax[j-1]; k++) {
                if (bs[j-1][k]) bs[i][sum[j+1][i]+k] = true;
            }
        }
        bs[i][mmax[i]=sum[1][i]] = true;
    }
    while (1) {
        if (bs[n][k]) {
            k++;
            continue;
        }
        printf("%d\n", k);
        return 0;
    }
    return 0;
}
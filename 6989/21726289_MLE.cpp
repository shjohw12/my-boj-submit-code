#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e6+5;

int sum[155][155];
set <int> s[155];
int main() {
    int n,k; scanf("%d", &n);
    for (int i=1; i<=n; i++) scanf("%d", &sum[i][i]);
    scanf("%d", &k);
    for (int i=1; i<=n; i++) {
        for (int j=i+1; j<=n; j++) sum[i][j] = sum[i][j-1]*2 + sum[j][j] - sum[i][j-2];
    }
    s[0].insert(0);
    for (int i=1; i<=n; i++) {
        s[i] = s[i-1];
        for (int j=i-1; j>=1; j--) {
            for (int a : s[j-1]) {
                s[i].insert(sum[j+1][i] + a);
            }
        }
        s[i].insert(sum[1][i]);
    }
    while (1) {
        if (s[n].count(k)) {
            k++;
            continue;
        }
        printf("%d\n", k);
        return 0;
    }
    return 0;
}
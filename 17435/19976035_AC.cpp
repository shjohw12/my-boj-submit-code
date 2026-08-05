#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 2e5+5;

int lca[nsize][24];
int main() {
    int m;
    scanf("%d", &m);
    for (int i = 1; i <= m; i++) {
        scanf("%d", &lca[i][0]);
    }
    for (int i = 1; i < 24; i++) {
        for (int j = 1; j <= m; j++) {
            lca[j][i] = lca[lca[j][i-1]][i-1];
        }
    }
    int Q;
    scanf("%d", &Q);
    while (Q--) {
        int n, x;
        scanf("%d%d", &n, &x);
        int k = 1 << 23;
        for (int i = 23, k = 1 << 23; k > 0; i--, k >>= 1) {
            if (k & n) {
                x = lca[x][i];
            }
        }
        printf("%d\n", x);
    }
    return 0;
}
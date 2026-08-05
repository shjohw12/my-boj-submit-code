#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

bool A[55][55];
int main() {
    int n, m, k;
    scanf("%d %d", &n,&m);
    for (int i = 1; i <= n; i++) {
        getchar();
        for (int j = 1; j <= m; j++) {
            if (getchar() == '1') A[i][j] = true;
        }
    }
    scanf("%d", &k);
    int res = 0;
    for (int i = 1; i <= n; i++) {
        int off = 0;
        for (int j = 1; j <= m; j++) if (!A[i][j]) off++;
        if ((off > k) || ((k - off) & 1)) continue;
        int same = 1;
        for (int r = 1; r <= n; r++) {
            if (i == r) continue;
            int j;
            for (j = 1; j <= m; j++) {
                if (A[i][j] != A[r][j]) break;
            }
            if (j > m) same++;
        }
        res = max(same, res);
    }
    printf("%d", res);
    return 0;
}
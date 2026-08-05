#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define ABS(x) ( ((x) >= 0) ? (x) : (-(x)) )
#define MIN(x, y) ( ((x) < (y)) ? (x) : (y) )
#define MAX(x, y) ( ((x) > (y)) ? (x) : (y) )
#define SWAP(x, y) { \
    int ttmp = x; \
    x = y; \
    y = ttmp; \
}
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <int, ll> pil;
typedef pair <ll, int> pli;

bool A[41][41];
bool B[11][11];
bool C[11][11];
int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);
    while (k--) {
        int r, c;
        scanf(" %d %d", &r, &c);
        memset(B, false, sizeof(B));
        for (int i = 1; i <= r; i++) {
            for (int j = 1; j <= c; j++) {
                int t;
                scanf(" %d", &t);
                if (t > 0) B[i][j] = true;
            }
        }
        bool attached = false;
        int curr = r, curc = c;
        memcpy(C, B, sizeof(B));
        for (int i = 0; i < 4; i++) {
            int j, k;
            for (j = 1; j <= n; j++) {
                if (j + curr - 1 > n) break;
                for (k = 1; k <= m; k++) {
                    if (k + curc - 1 > m) break;
                    bool fail = false;
                    for (int ii = 1; ii <= curr; ii++) {
                        for (int jj = 1; jj <= curc; jj++) {
                            if (A[ii + j - 1][jj + k - 1] && C[ii][jj]) {
                                fail = true;
                                break;
                            }
                        }
                        if (fail) break;
                    }
                    if (!fail) {
                        attached = true;
                        break;
                    }
                }
                if (attached) break;
            }
            if (attached) {
                for (int ii = 1; ii <= curr; ii++) {
                    for (int jj = 1; jj <= curc; jj++) {
                        if (C[ii][jj]) A[ii + j - 1][jj + k - 1] = true;
                    }
                }
                break;
            }
            memcpy(B, C, sizeof(C));
            memset(C, false, sizeof(C));
            for (int j = 1; j <= curc; j++) {
                for (int k = 1; k <= curr; k++) {
                    C[j][k] = B[curr + 1 - k][j];
                }
            }
            SWAP(curr, curc);
        }
    }
    int res = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (A[i][j]) res++;
        }
    }
    printf("%d", res);
    return 0;
}
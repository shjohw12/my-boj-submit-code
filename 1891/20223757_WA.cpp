#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

int s[55];
int res[55];

int main() {
    int d;
    ll x, y;
    bool xn = false, yn = false;
    scanf("%d ", &d);
    for (int i = 1; i <= d; i++) {
        s[i] = getchar() - '0';
    }
    if (x < 0) {
        x = -x;
        xn = true;
    }
    if (y < 0) {
        y = -y;
        yn = true;
    }
    scanf("%lld%lld", &x, &y);
    memcpy(res+1, s+1, sizeof(int)*d);
    if ((x & (1LL << d)) || (y & (1LL << d))) {
        printf("-1");
        return 0;
    }
    for (int i = 0; i < d; i++) {
        if (x & (1LL << i)) {
            int j;
            for (j = i; j < d; j++) {
                if (res[d-j] == 1) {
                    res[d-j] = 2;
                    if (xn) break;
                }
                else if (res[d-j] == 4) {
                    res[d-j] = 3;
                    if (xn) break;
                }
                else if (res[d-j] == 2) {
                    res[d-j] = 1;
                    if (!xn) break;
                }
                else {
                    res[d-j] = 4;
                    if (!xn) break;
                }
            }
            if (j == d) {
                printf("-1");
                return 0;
            }
        }
        if (y & (1LL << i)) {
            int j;
            for (j = i; j < d; j++) {
                if (res[d-j] == 1) {
                    res[d-j] = 4;
                    if (yn) break;
                }
                else if (res[d-j] == 4) {
                    res[d-j] = 1;
                    if (!yn) break;
                }
                else if (res[d-j] == 2) {
                    res[d-j] = 3;
                    if (yn) break;
                }
                else {
                    res[d-j] = 2;
                    if (!yn) break;
                }
            }
            if (j == d) {
                printf("-1");
                return 0;
            }
        }
    }
    for (int i = 1; i <= d; i++) printf("%d", res[i]);
    return 0;
}
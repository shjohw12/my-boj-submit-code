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

int main() {
    int d;
    ll x, y;
    bool xn = false, yn = false;
    scanf("%d ", &d);
    for (int i = 1; i <= d; i++) {
        s[i] = getchar() - '0';
    }
    scanf("%lld%lld", &x, &y);
    if (x < 0) {
        x = -x;
        xn = true;
    }
    if (y < 0) {
        y = -y;
        yn = true;
    }
    for (int i = 0; i <= d; i++) {
        if (x & (1LL << i)) {
            int j;
            for (j = i; j < d; j++) {
                if (s[d-j] == 1) {
                    s[d-j] = 2;
                    if (xn) break;
                }
                else if (s[d-j] == 4) {
                    s[d-j] = 3;
                    if (xn) break;
                }
                else if (s[d-j] == 2) {
                    s[d-j] = 1;
                    if (!xn) break;
                }
                else {
                    s[d-j] = 4;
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
                if (s[d-j] == 1) {
                    s[d-j] = 4;
                    if (yn) break;
                }
                else if (s[d-j] == 4) {
                    s[d-j] = 1;
                    if (!yn) break;
                }
                else if (s[d-j] == 2) {
                    s[d-j] = 3;
                    if (yn) break;
                }
                else {
                    s[d-j] = 2;
                    if (!yn) break;
                }
            }
            if (j == d) {
                printf("-1");
                return 0;
            }
        }
    }
    for (int i = 1; i <= d; i++) printf("%d", s[i]);
    return 0;
}
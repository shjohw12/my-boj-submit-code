#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

int n;
bool A[16][16];
int res, tmp;

void f(int r) {
    if (r > n) {
        res++;
        return;
    }
    for (int i = 1; i <= n; i++) {
        if (r == 1) {
            if (n & 1) {
                if (i == n/2+1) {
                    tmp = res;
                }
                else if (i == n/2+2) {
                    printf("%d", res + tmp);
                    exit(0);
                }
            }
            else {
                if (i == n/2+1) {
                    printf("%d", res*2);
                    exit(0);
                }
            }
        }
        int j = 1;
        for (;j < r; j++) {
            if (A[j][i]) break;
            if ((i+j <= 9) && A[r-j][i+j]) break;
            if ((i-j > 0) && A[r-j][i-j]) break;
        }
        if (j < r) continue;
        A[r][i] = true;
        f(r+1);
        A[r][i] = false;
    }
}

int main() {
    scanf("%d", &n);
    f(1);
    return 0;
}
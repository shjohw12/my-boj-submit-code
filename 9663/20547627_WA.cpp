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
int loc[16];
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
            if (loc[j] == i) break;
            if (r - j == abs(i - loc[j])) break;
        }
        if (j < r) continue;
        loc[r] = i;
        f(r+1);
    }
}

int main() {
    scanf("%d", &n);
    f(1);
    printf("0");
    return 0;
}
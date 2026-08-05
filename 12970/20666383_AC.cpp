#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

int main() {
    int n, k;
    scanf("%d%d",&n,&k);
    if (k == 0) {
        while (n--) printf("A");
        return 0;
    }
    for (int i = 0; i <= n; i++) {
        if ((n-i)*i < k) continue;
        int bcnt = 0;
        while (k >= i) {
            k -= i;
            bcnt++;
        }
        if (k == 0) {
            n -= i + bcnt;
            while (n--) printf("B");
            while (i--) printf("A");
            while (bcnt--) printf("B");
            return 0;
        }
        n -= i + bcnt + 1;
        while (n--) printf("B");
        i -= k;
        while (k--) printf("A");
        printf("B");
        while (i--) printf("A");
        while (bcnt--) printf("B");
        return 0;
    }
    printf("-1");
    return 0;
}
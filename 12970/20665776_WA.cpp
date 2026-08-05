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
    if (n ==2 && k==1) {
        printf("AB");
        return 0;
    }
    for (int i = 0; i <= n; i++) {
        // i : B의 개수, 0부터 n-i 의 수 i개 합으로 k만들기
        if ((n-i)*i < k) continue;
        int bcnt = 0;
        int cn = n;
        while (cn >= n-i) {
            cn -= n-i;
            bcnt++;
        }
        int ncn = n - cn - 1 - bcnt;
        while (cn--) printf("A");
        printf("B");
        while (ncn--) printf("A");
        while (bcnt--) printf("B");
        return 0;
    }
    printf("-1");
    return 0;
}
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
    int n, m, k;
    scanf("%d%d%d", &n,&m,&k);
    while (k > 0) {
        if (m * 2 > n) {
            m--, k--;
        }
        else {
            n--, k--;
        }
    }
    printf("%d", min(n/2, m));
    return 0;
}
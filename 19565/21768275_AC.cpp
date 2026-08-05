#include <bits/stdc++.h>
#define pb push_back
#define fi first
#define se second
using namespace std;
using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;



int main() {
    int n; scanf("%d", &n);
    printf("%d\n1 %d ", n*n+1, n);
    pii cur = {1, n};
    while (cur != make_pair(1, 1)) {
        if (cur.fi == n && cur.se == n) {
            cur = {n, 1};
        }
        else if (cur.fi == n && cur.se == 1) {
            cur = {1, --n};
        }
        else if (cur.se == n) {
            cur = {n, cur.fi+1};
        }
        else {
            cur = {cur.se, cur.fi};
        }
        printf("%d ", cur.se);
    }
    return 0;
}
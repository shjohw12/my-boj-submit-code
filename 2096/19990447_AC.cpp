#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 1e5+5;

int mindp[3], maxdp[3], tmp[3];
int main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        int a, b, c;
        scanf("%d%d%d", &a, &b, &c);
        tmp[0] = max(maxdp[0] + a, maxdp[1] + a);
        tmp[1] = max(maxdp[0] + b, max(maxdp[1] + b, maxdp[2] + b));
        tmp[2] = max(maxdp[1] + c, maxdp[2] + c);
        memcpy(maxdp, tmp, sizeof(tmp));
        tmp[0] = min(mindp[0] + a, mindp[1] + a);
        tmp[1] = min(mindp[0] + b, min(mindp[1] + b, mindp[2] + b));
        tmp[2] = min(mindp[1] + c, mindp[2] + c);
        memcpy(mindp, tmp, sizeof(tmp));
    }
    printf("%d %d", max(maxdp[0], max(maxdp[1], maxdp[2])),
    min(mindp[0], min(mindp[1], mindp[2])));
    return 0;
}
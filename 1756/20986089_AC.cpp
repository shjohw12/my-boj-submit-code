#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 3e5+5;

int oven[N];
int rmin[N];
int main() {
    int d, n;
    scanf("%d%d", &d,&n);
    for (int i=1; i<=d; i++) scanf("%d", oven+i);
    rmin[1] = oven[1];
    for (int i=2; i<=d; i++) {
        rmin[i] = min(rmin[i-1], oven[i]);
    }
    int cur = d+1;
    while (n--) {
        cur--;
        int pz;
        scanf("%d", &pz);
        while (cur > 0 && rmin[cur] < pz) cur--;
        if (!cur) {
            printf("0");
            return 0;
        }
    }
    printf("%d\n", cur);
    return 0;
}
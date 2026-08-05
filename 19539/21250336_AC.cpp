#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

int main() {
    int n;
    scanf("%d", &n);
    int cnt1 = 0, cnt = 0, sum = 0;
    for (int i=1; i<=n; i++) {
        int a;
        scanf("%d", &a);
        if (!a) continue;
        sum += a;
        if (a == 1) cnt1++;
        else cnt += a/2 + ((a&1) ? -1 : 0);
    }
    if (sum % 3 > 0) {
        printf("NO\n");
        return 0;
    }
    printf("%s\n", (cnt1 <= cnt) ? "YES" : "NO");
    return 0;
}
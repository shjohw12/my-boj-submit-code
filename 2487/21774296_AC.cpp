#include <bits/stdc++.h>
#define pb push_back
#define fi first
#define se second
using namespace std;
using ll = long long;
using pii = pair <int, int>;
using pll = pair <ll, ll>;

int A[20005], visited[20005];

int gcd(int a, int b) {
    return b ? gcd(b, a%b) : a;
}

int main() {
    int n; scanf("%d", &n);
    for (int i=1; i<=n; i++) scanf("%d", A+i);
    ll res = 1;
    for (int i=1; i<=n; i++) {
        if (visited[i]) continue;
        int cur = A[i], cnt = 1;
        while (cur != i) {
            visited[cur] = 1;
            cur = A[cur];
            cnt++;
        }
        res = res*cnt/gcd(res,cnt);
    }
    printf("%lld\n", res);
    return 0;
}
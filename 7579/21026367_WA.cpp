#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;

int A[105];
int B[10001];
int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    for (int i=1; i<=n; i++) scanf("%d", A+i);
    for (int i=1; i<=n; i++) {
        int a;
        scanf("%d", &a);
        B[a] = max(B[a], A[i]);
    }
    if (B[0] >= m) {
        printf("0");
        return 0;
    }
    for (int i=1;;i++) {
        for (int j=0; j<=(i>>1); j++) {
            if (B[j] == 0 || B[i-j] == 0) continue;
            B[i] = max(B[i], B[j]+B[i-j]);
        }
        if (B[i] >= m) {
            printf("%d", i);
            return 0;
        }
    }
    return 0;
}
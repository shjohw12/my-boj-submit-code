#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define Swap(x, y, Type) { \
    Type Tmp = (x); \
    (x) = (y); \
    (y) = Tmp; \
}
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
const int Size = 1025;

ll A[Size][Size];
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            ll t;
            scanf(" %lld", &t);
            A[i][j] = A[i-1][j] + A[i][j-1] - A[i-1][j-1] + t;
        }
    }
    while (m--) {
        int a, b, c, d;
        scanf(" %d %d %d %d", &a, &b, &c, &d);
        printf("%lld\n", A[c][d] - A[a-1][d] - A[c][b-1] + A[a-1][b-1]);
    }
    return 0;
}
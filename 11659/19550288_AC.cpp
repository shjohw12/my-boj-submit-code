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
const int Size = 1e5+1;

ll A[Size];
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    scanf(" %lld", A+1);
    for (int i = 2; i <= n; i++) {
        ll t;
        scanf(" %lld", &t);
        A[i] = A[i-1] + t;
    }
    while (m--) {
        int a, b;
        scanf(" %d %d", &a, &b);
        printf("%lld\n", A[b] - A[a-1]);
    }
    return 0;
}
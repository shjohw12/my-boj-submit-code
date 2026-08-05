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
const int nsize = 1e6+1;
const int msize = 1e3+1;

int A[nsize];
int B[msize];
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    ll res = 0;
    for (int i = 1; i <= n; i++) {
        int t;
        scanf(" %d", &t);
        A[i] = (A[i-1] + t) % m;
        if (A[i] == 0) res++;
        B[A[i]]++;
    }
    for (int i = 0; i < m; i++) {
        int b = B[i];
        res += (b*(b-1))/2;
    }
    printf("%lld\n", res);
    return 0;
}
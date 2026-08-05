#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

void f(int s, int e, int r, int n) {
    if (n == 1) {
        printf("%d %d\n", s, e);
        return;
    }
    f(s, r, e, n-1);
    f(s, e, r, 1);
    f(r, e, s, n-1);
}

int main() {
    int n;
    scanf("%d", &n);
    int res = 1;
    for (int i = 1; i <= n; i++) res *= 2;
    res--;
    printf("%d\n", res);
    f(1, 3, 2, n);
    return 0;
}
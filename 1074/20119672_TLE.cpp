#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 4e4+5;

int r, c, res;
void f(int r1, int c1, int r2, int c2) {
    if (r1 == r2) {
        if (r == r1 && c == c1) {
            printf("%d", res);
            exit(0);
        }
        res++;
        return;
    }
    int l = (r2 - r1 + 1) / 2;
    f(r1, c1, r1+l-1, c1+l-1);
    f(r1, c1+l, r1+l-1, c2);
    f(r1+l, c1, r2, c1+l-1);
    f(r1+l, c1+l, r2, c2);
}

int main() {
    int n;
    scanf("%d%d%d", &n,&r,&c);
    int k = 1;
    for (int i = 1; i <= n; i++) k *= 2;
    f(0, 0, k-1, k-1);
    return 0;
}
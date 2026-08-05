#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e5+5;

int x[505][505], idx[N];

int f(int le, int ri) {
    if (le == ri) return 0;
    int m = x[le][ri];
    int i = idx[m];
    if (i == le) return m - x[le+1][ri] + f(le+1, ri);
    if (i == ri) return m - x[le][ri-1] + f(le, ri-1);
    return m - x[le][i-1] + m - x[i+1][ri] + f(le, i-1) + f(i+1, ri);
}


int main() {
    int n;
    scanf("%d", &n);
    for (int i=1; i<=n; i++) {
        scanf("%d", &x[i][i]);
        idx[x[i][i]] = i;
    }
    for (int i=1; i<n; i++) {
        for (int j=i+1; j<=n; j++) {
            x[i][j] = max(x[i][j-1], x[j][j]);
        }
    }
    printf("%d\n", f(1, n));
    return 0;
}
#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 55;

int n, m;
bool dif[nmax][nmax];
int res;

void f(int r, int c, int s) {
    if (r > n - 2 || c > m - 2) {
        res = max(res, s);
        return;
    }
    if (dif[r][c]) s++;
    f(r+1, c, s);
    f(r, c+1, s);
}

int main() {
    scanf("%d%d", &n,&m);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            char c;
            scanf(" %c", &c);
            dif[i][j] = c - '0';
        }
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            char c;
            scanf(" %c", &c);
            dif[i][j] = (c - '0' != dif[i][j]) ? true : false;
        }
    }
    f(0, 0, 0);
    printf("%d", res);
    return 0;
}
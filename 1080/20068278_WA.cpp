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
char A[nmax][nmax];
char B[nmax][nmax];
bool visited[nmax][nmax];
int res;

void f(int r, int c) {
    visited[r][c] = true;
    if (A[r][c] != B[r][c]) {
        res++;
        for (int i = r; i < r+3; i++) {
            for (int j = c; j < c+3; j++) {
                A[i][j] = (A[i][j] == '0') ? '1' : '0';
            }
        }
    }
    if (!visited[r+1][c] && r < n-3) f(r+1, c);
    if (!visited[r][c+1] && c < m-3) f(r, c+1);
}

int main() {
    scanf("%d%d", &n,&m);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            char c;
            scanf(" %c", &c);
            A[i][j] = c;
        }
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            char c;
            scanf(" %c", &c);
            B[i][j] = c;
        }
    }
    if (n >= 3 && m >= 3) f(0, 0);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (A[i][j] != B[i][j]) {
                printf("-1");
                return 0;
            }
        }
    }
    printf("%d", res);
    return 0;
}
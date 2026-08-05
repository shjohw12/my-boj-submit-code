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
typedef pair <ll, ll> pll;
const int nsize = 52;

char A[52][52];
bool visited[51][51];
int ir, ic;

void dfs(int r, int c, char ch, int k) {
    if (r == ir && c == ic) {
        if (k >= 4) {
            printf("Yes");
            exit(0);
        }
        if (k > 0) return;
    }
    else visited[r][c] = true;
    if (A[r+1][c] == ch && (!visited[r+1][c])) dfs(r+1, c, ch, k+1);
    if (A[r-1][c] == ch && (!visited[r-1][c])) dfs(r-1, c, ch, k+1);
    if (A[r][c+1] == ch && (!visited[r][c+1])) dfs(r, c+1, ch, k+1);
    if (A[r][c-1] == ch && (!visited[r][c-1])) dfs(r, c-1, ch, k+1);
    visited[r][c] = false;
}

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= n; i++) {
        getchar();
        for (int j = 1; j <= m; j++) {
            A[i][j] = getchar();
        }
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            ir = i, ic = j;
            dfs(i, j, A[i][j], 0);
            visited[i][j] = true;
        }
    }
    printf("No");
    return 0;
}
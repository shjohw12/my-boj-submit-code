#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

int A[9][9];

void dfs(int r, int c) {
    if (r == 9) {
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                printf("%d ", A[i][j]);
            }
            printf("\n");
        }
        exit(0);
    }
    if (!A[r][c]) {
        bool B[10];
        memset(B, false, sizeof(B));
        for (int i = 0; i < 9; i++) {
            B[A[r][i]] = true;
            B[A[i][c]] = true;
        }
        int rs = r / 3 * 3, cs = c / 3 * 3;
        for (int i = rs; i < rs + 3; i++) {
            for (int j = cs; j < cs + 3; j++) {
                B[A[i][j]] = true;
            }
        }
        for (int i = 1; i <= 9; i++) {
            if (!B[i]) {
                A[r][c] = i;
                (c == 8) ? dfs(r+1, 0) : dfs(r, c+1);
                A[r][c] = 0;
            }
        }
    }
    else (c == 8) ? dfs(r+1, 0) : dfs(r, c+1);
}

int main() {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) scanf("%d", &A[i][j]);
    }
    dfs(0, 0);
    return 0;
}
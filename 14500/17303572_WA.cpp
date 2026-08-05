#include <stdio.h>

int A[502][502];
int max;
void f(int row, int col, int value, int move)
{
    if (!A[row][col]) return;
    else A[row][col] = 0;
    if (move == 4) {
        if (value > max) max = value;
        return;
    }
    int t = A[row+1][col];
    f(row + 1, col, value + A[row+1][col], move+1);
    A[row+1][col] = t;
    t = A[row-1][col];
    f(row - 1, col, value + A[row-1][col], move+1);
    A[row-1][col] = t;
    t = A[row][col+1];
    f(row, col + 1, value + A[row][col+1], move+1);
    A[row][col+1] = t;
    t = A[row][col-1];
    f(row, col - 1, value + A[row][col-1], move+1);
    A[row][col-1] = t;
}
int main()
{
    int n, m;
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= n; i++) {
        int *p = A[i];
        for (int j = 1; j <= m; j++) {
            scanf(" %d", p+j);
        }
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int up = A[i-1][j], down = A[i+1][j],
            left = A[i][j-1], right = A[i][j+1];
            if ((!up) || (!down) || (!left) || (!right)) continue;
            int t = A[i][j] + up + down + left + right;
            if (t-up > max) max = t-up;
            if (t-down > max) max = t-down;
            if (t-left > max) max = t-left;
            if (t-right > max) max = t+right;
        }
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            f(i, j, A[i][j], 1);
        }
    }
    printf("%d", max);
    return 0;
}
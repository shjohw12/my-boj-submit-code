#include <stdio.h>
using namespace std;

int n, m, big;
int A[1001][1001];

int gcd(int a, int b)
{
    if (b == 0) return a;
    return gcd(b, a % b);
}

int f(int row, int col)
{
    if (A[row][col]) return A[row][col];
    if (row == col) return A[row][col] = 1;
    int min = 987654321;
    int half = row / 2;
    for (int i = 1; i <= half; i++) {
        int cur = f(i, col) + f(row-i, col);
        if (cur < min) min = cur;
    }
    half = col / 2;
    for (int i = 1; i <= half; i++) {
        int cur = f(row, i) + f(row, col-i);
        if (cur < min) min = cur;
    }
    int a = row, b = row;
    if (row < col) a = col;
    else b = col;
    int g = gcd(a, b);
    a /= g;
    b /= g;
    for (int i = 1;; i++) {
        int na = a*i;
        if (na > big) break;
        int nb = b*i;
        A[na][nb] = A[nb][na] = min;
    }
    return min;
}

int main()
{
    scanf("%d %d", &n, &m);
    if (n < m) big = m;
    else big = n;
    printf("%d", f(n, m));
    return 0;
}
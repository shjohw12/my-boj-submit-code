#include <stdio.h>
using namespace std;

int n;
long long A[10][100][100][100];

long long c2(int k)
{
    if (k == 2) return 2;
    if (k == 4) return 6;
    if (k == 6) return 20;
    if (k == 8) return 70;
    return 252;
}

long long c3(int k)
{
    if (k == 3) return 6;
    if (k == 6) return 90;
    return 1680;
}

long long f(int lev, int r, int g, int b)
{
    if ((r < 0) || (g < 0) || (b < 0)) return 0;
    if (lev == n) return 1;
    if (A[lev][r][g][b]) return A[lev][r][g][b];
    int newlev = lev + 1;
    long long sum = f(newlev, r-newlev, g, b) + f(newlev, r, g-newlev, b) + f(newlev, r, g, b-newlev);
    if (newlev % 2 == 0) {
        int a = newlev / 2;
        sum += (f(newlev, r-a, g-a, b) + f(newlev, r-a, g, b-a) + f(newlev, r, g-a, b-a)) * c2(newlev);
    }
    if (newlev % 3 == 0) {
        int a = newlev / 3;
        sum += f(newlev, r-a, g-a, b-a) * c3(newlev);
    }
    return A[lev][r][g][b] = sum;
}

int main()
{
    int r, g, b;
    scanf("%d %d %d %d", &n, &r, &g, &b);
    printf("%lld", f(0, r, g, b));
    return 0;
}
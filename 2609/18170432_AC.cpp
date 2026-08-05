#include <stdio.h>
using namespace std;

int GCD(int a, int b)
{
    if (b == 0) return a;
    return GCD(b, a % b);
}
int main()
{
    int a, b;
    scanf("%d %d", &a, &b);
    if (a < b) {
        int t = a;
        a = b;
        b = t;
    }
    int G = GCD(a, b);
    int L = G * (a / G) * (b / G);
    printf("%d\n%d", G, L);
    return 0;
}
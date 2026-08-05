#include <stdio.h>

int A[1000001];
int main()
{
    int n, b, c;
    long long res = 0;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf(" %d", A+i);
    }
    scanf(" %d %d", &b, &c);
    for (int i = 1; i <= n; i++) {
        int t = A[i] - b;
        res++;
        if (t <= 0) continue;
        res += t / c;
        if (t % c) res++;
    }

    printf("%lld", res);
    return 0;
}
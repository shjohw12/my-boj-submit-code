#include <stdio.h>
#include <limits.h>
using namespace std;
int A[11];
int n;
int min = INT_MAX, max = INT_MIN;
void f(int idx, int value, int add, int sub, int mul, int div)
{
    if (idx == n - 1) {
        if (value > max) max = value;
        if (value < min) min = value;
        return;
    }
    if (add > 0) f(idx + 1, value + A[idx + 1], add - 1, sub, mul, div);
    if (sub > 0) f(idx + 1, value - A[idx + 1], add, sub - 1, mul, div);
    if (mul > 0) f(idx + 1, value * A[idx + 1], add, sub, mul - 1, div);
    if (div > 0) f(idx + 1, value / A[idx + 1], add, sub, mul, div - 1);
}
int main()
{
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf(" %d", A + i);
    }
    int add, sub, mul, div;
    scanf(" %d %d %d %d", &add, &sub, &mul, &div);
    f(0, A[0], add, sub, mul, div);
    printf("%d\n%d", max, min);
    return 0;
}
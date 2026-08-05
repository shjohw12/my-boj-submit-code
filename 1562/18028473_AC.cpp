#include <stdio.h>
using namespace std;
#define R 1000000000

int A[101][1024][10];
int P[10] = {1, 2, 4, 8, 16, 32, 64, 128, 256, 512};

int f(int rem, int sts, int dig)
{
    if (A[rem][sts][dig]) return A[rem][sts][dig];
    int yet = 10;
    for (int i = 0; i < 10; i++) {
        if (sts & P[i]) yet--;
    }
    if (yet > rem) return 0;
    if (rem == 0) return 1;

    if (dig == 0) return A[rem][sts][dig] = f(rem-1, sts|P[1], 1) % R;
    else if (dig == 9) return A[rem][sts][dig] = f(rem-1, sts|P[8], 8) % R;
    else {
        return A[rem][sts][dig] = ((f(rem-1, sts|P[dig-1], dig-1) % R) +
        (f(rem-1, sts|P[dig+1], dig+1) % R)) % R;
    }
}

int main()
{
    int n;
    scanf("%d", &n);
    int res = 0;
    for (int i = 1; i < 10; i++) {
        res = (res + (f(n-1, P[i], i) % R)) % R;
    }
    printf("%d", res);
    return 0;
}
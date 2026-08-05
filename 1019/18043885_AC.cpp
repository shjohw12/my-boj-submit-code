#include <stdio.h>
using namespace std;

long long A[10];

int power_10(int k)
{
    if (k == 0) return 1;
    if (k == 1) return 10;
    return power_10(k/2) * power_10(k - (k/2));
}

int main()
{
    long long n;
    scanf("%lld", &n);
    long long k = n;
    for (int i = 0;; i++) {
        if (k == 0) {
            k = i;
            break;
        }
        k /= 10;
    }
    long long p = power_10(k - 1);
    for (int i = k; i >= 1; i--) {
        // 현재 자릿수 i
        long long f = n / p; // 맨 앞자리
        long long com = ((i - 1) * p * f) / 10;
        for (int j = 0; j < 10; j++) {
            A[j] += com;
        }
        for (int j = 0; j < f; j++) {
            A[j] += p;
        }
        n -= f * p;
        A[f] += n + 1;
        p /= 10;
    }
    A[0] -= k;
    long long sub = 9;
    for (int i = k - 1; i >= 1; i--) {
        A[0] -= sub * i;
        sub *= 10;
    }
    for (int i = 0; i < 10; i++) {
        printf("%lld ", A[i]);
    }
    return 0;
}
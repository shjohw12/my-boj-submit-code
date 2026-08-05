#include <stdio.h>
#include <math.h>
using namespace std;
#define SIZE 2000001

int P[SIZE];
int A[SIZE];

int main()
{
    for (int i = 2; i < SIZE; i++) {
        if (P[i]) continue;
        for (int j = i*2; j < SIZE; j += i) {
            if (P[j] == 0) P[j] = i;
        }
    }
    int n;
    scanf("%d", &n);
    long long res = n;
    while (n--) {
        int t;
        scanf(" %d", &t);
        A[t]++;
        if (P[t] != 0) {
            int lim = sqrt(t);
            for (int i = P[t]; i <= lim; i++) {
                if (t % i == 0) {
                    A[i]++;
                    if (t != i * i) A[t / i]++;
                }
            }
        }
    }
    for (int i = 2; i < SIZE; i++) {
        long long cur = A[i];
        if ( (cur > 1) && (cur*i > res) ) res = cur*i;
    }
    printf("%lld", res);
    return 0;
}
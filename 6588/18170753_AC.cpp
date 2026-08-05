#include <stdio.h>
using namespace std;

bool not_prime[1000001];

int main()
{
    for (int i = 2; i <= 1000000; i++) {
        if (not_prime[i]) continue;
        for (int j = i*2; j <= 1000000; j += i) not_prime[j] = true;
    }
    while (1) {
        int n;
        scanf("%d ", &n);
        if (n == 0) break;
        for (int i = 3;; i++) {
            if ( (not_prime[i]) || (not_prime[n - i]) ) continue;
            printf("%d = %d + %d\n", n, i, n-i);
            break;
        }
    }
    return 0;
}
#include <stdio.h>
using namespace std;
#define SIZE (100001)
#define R (1000000007)

long long A[SIZE];

long long f(int k)
{
    if (A[k]) return A[k];
    return A[k] = ((f(k - 1) * k) % R + 1) % R;
}

int main()
{
    A[0] = 1;
    int n;
    scanf("%d ", &n);
    int N = 0, C = 0, CN = 0;
    for (int i = 0; i < n; i++) {
        char c;
        int nc = 0;
        while ((c = getchar()) != '\n') {
            if (nc == 4) continue;
            if (c == 'N') {
                switch (nc) {
                    case 0:
                        nc = 1;
                        break;
                    case 2:
                        nc = 3;
                        break;
                }
            }
            else if (c == 'C') {
                switch (nc) {
                    case 0:
                        nc = 2;
                        break;
                    case 1:
                        nc = 4;
                        break;
                    case 3:
                        nc = 4;
                        break;
                }
            }
        }
        switch (nc) {
            case 1:
                N++;
                break;
            case 2:
                C++;
                break;
            case 3:
                CN++;
                break;
        }
    }
    long long res;
    res = (f(N)*f(C)) % R;
    res = ((CN+1) * res) % R;
    res = (f(n) - res) % R;
    if (res < 0) res += R;
    printf("%d", res);
    return 0;
}
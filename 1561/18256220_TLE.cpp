#include <stdio.h>
using namespace std;
#define SIZE 10001

int A[SIZE];
int n, m;
int main()
{
    scanf("%d %d", &n, &m);
    if (n <= m) {
        printf("%d", n);
        return 0;
    }
    for (int i = 1; i <= m; i++) scanf(" %d", A+i);
    long long left = 0, half, cnt;
    unsigned long long right = -1;
    while (1) {
        half = (left + right) / 2;
        cnt = m;
        for (int i = 1; i <= m; i++) {
            cnt += (half / A[i]);
        }
        if (left == half) break;
        if (cnt < n) left = half;
        else if (cnt > n) right = half;
        else break;
    }
    if (cnt == n) {
        while (1) {
            for (int i = m; i >= 1; i--) {
                if (half % A[i] == 0) {
                    printf("%d", i);
                    return 0;
                }
            }
            half--;
        }
    }
    half++;
    for (int i = 1; i <= m; i++) {
        if (half % A[i] == 0) {
            if ((++cnt) == n) {
                printf("%d", i);
                return 0;
            }
        }
    }
    return 0;
}
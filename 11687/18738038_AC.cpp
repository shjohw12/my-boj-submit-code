#include <stdio.h>
using namespace std;

int A[20];
int f(int k) {
    if (A[k]) return A[k];
    return A[k] = 5 * f(k - 1);
}
int main() {
    int m;
    scanf("%d", &m);
    A[1] = 5;
    for (int i = ((m * 4) / 5) * 5;; i += 5) {
        int res = 0;
        for (int j = 1;; j++) {
            int sum = i / f(j);
            if (sum == 0) break;
            res += sum;
        }
        if (res >= m) {
            if (res > m) printf("-1");
            else printf("%d", i);
            break;
        }
    }
    return 0;
}
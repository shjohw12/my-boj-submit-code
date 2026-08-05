#include <stdio.h>
using namespace std;

int main() {
    int m;
    scanf("%d", &m);
    for (int i = ((m * 4) / 5) * 5;; i += 5) {
        int res = 0;
        for (int j = 5;; j *= 5) {
            int sum = i / j;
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
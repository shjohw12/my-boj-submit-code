#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, l, c;
    scanf("%d %d %d", &n, &l, &c);
    int a = (c + 1) / (l + 1);
    if (a % 13 == 0) a--;
    int b = 0;
    if (n % a > 0) {
        b = 1;
        if ((n % a % 13 == 0) && (a - 1 % 13 == 0)) b = 2;
    }
    printf("%d", n / a + b);
    return 0;
}
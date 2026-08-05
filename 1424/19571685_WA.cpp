#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, l, c;
    scanf("%d %d %d", &n, &l, &c);
    int a = (c + 1) / (l + 1);
    if (a % 13 == 0) a--;
    printf("%d", n / a + (n % a == 13 ? 2 : 1));
    return 0;
}
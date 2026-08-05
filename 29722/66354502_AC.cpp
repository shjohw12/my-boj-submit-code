#include<bits/stdc++.h>
using namespace std;

int main() {
    // ios::sync_with_stdio(0);
    // cin.tie(0);

    int y, m, d;
    scanf("%d-%d-%d", &y, &m, &d);

    int n;
    scanf("%d", &n);

    y += n / 360;
    n %= 360;

    m += n / 30;
    n %= 30;

    if (m >= 13) {
        m -= 12;
        y += 1;
    }

    d += n;
    if (d >= 31) {
        d -= 30;
        m += 1;
    }

    if (m >= 13) {
        m -= 12;
        y += 1;
    }

    printf("%d-%02d-%02d\n", y, m, d);


    return 0;
}
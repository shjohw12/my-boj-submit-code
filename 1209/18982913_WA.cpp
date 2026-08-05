#include <bits/stdc++.h>
using namespace std;

int A[2000];
int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf(" %d", A+i);
    int prev = A[0];
    int r1 = 0, r2 = 0;
    for (int i = 1; i < n; i++) {
        int cur = A[i];
        if (cur > prev) prev = cur;
        else if (prev > cur) r1 += prev - cur;
    }
    prev = A[0];
    for (int i = 1; i < n; i++) {
        int cur = A[i];
        if (cur < prev) prev = cur;
        else if (prev < cur) r2 += cur - prev;
    }
    if (r2 < r1) r1 = r2;
    printf("%d", r1);
    return 0;
}
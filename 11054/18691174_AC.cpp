#include <bits/stdc++.h>
using namespace std;

int n;
int A[1001];
int dp[1001][2];

int f(int idx, bool inc) {
    if (dp[idx][inc]) return dp[idx][inc];
    int cur = A[idx];
    int max = 0;
    for (int i = idx + 1; i <= n; i++) {
        int tmp;
        if ((cur < A[i]) && (inc)) {
            tmp = f(i, true);
            if (tmp > max) max = tmp;
        }
        else if (cur > A[i]) {
            tmp = f(i, false);
            if (tmp > max) max = tmp;
        }
    }
    return dp[idx][inc] = max + 1;
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) scanf(" %d", A+i);
    int res = f(1, true);
    for (int i = 2; i <= n; i++) {
        int tmp = f(i, true);
        if (res < tmp) res = tmp;
    }
    printf("%d", res);
    return 0;
}
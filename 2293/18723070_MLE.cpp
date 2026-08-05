#include <bits/stdc++.h>
using namespace std;

int A[100];
int dp[100][10001];
int n;

int f(int idx, int sum) {
    if (dp[idx][sum]) return dp[idx][sum];
    if (sum == 0) return dp[idx][sum] = 1;
    int cur = A[idx];
    if ((sum < cur) || (idx == n)) return 0;
    int res = 0;
    int tmp = sum;
    do {
        res += f(idx + 1, tmp);
    } while ((tmp -= cur) >= 0);
    return dp[idx][sum] = res;
}

int main() {
    int k;
    scanf("%d %d", &n, &k);
    for (int i = 0; i < n; i++) scanf(" %d", A+i);
    sort(A, A+n);
    printf("%d", f(0, k));
    return 0;
}
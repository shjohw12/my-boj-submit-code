#include <bits/stdc++.h>
using namespace std;
#define bias 2000000
#define MAX 4000000

int n, s, lim;
int A[40];
int L[MAX + 1];
int R[MAX + 1];
bool ll;

void f(int idx, int sum) {
    if (idx == lim) {
        if (ll) L[sum + bias]++;
        else R[sum + bias]++;
        return;
    }
    f(idx + 1, sum + A[idx]);
    f(idx + 1, sum);
}

int main() {
    scanf("%d %d", &n, &s);
    for (int i = 0; i < n; i++) scanf(" %d", A+i);
    lim = n / 2;
    ll = true;
    f(0, 0);
    lim = n;
    ll = false;
    f(n / 2, 0);
    int res = 0;
    for (int i = 0; i <= MAX; i++) {
        if ((s - i <= 0) && (s + MAX - i >= 0)) continue;
        res += L[i] * R[s + MAX - i];
    }
    if (s == 0) res--;
    printf("%d", res);
    return 0;
}
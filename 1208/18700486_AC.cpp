#include <bits/stdc++.h>
using namespace std;
#define bias 2000000
#define MAX 4000000

int n, s, lim;
int A[40];
long long L[MAX + 1];
long long R[MAX + 1];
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
    long long res = 0;
    for (int i = 0; i <= MAX; i++) {
        int ridx = s - i + MAX;
        if ((ridx < 0) || (ridx > MAX)) continue;
        res += L[i] * R[ridx];
    }
    if (s == 0) res--;
    printf("%lld", res);
    return 0;
}
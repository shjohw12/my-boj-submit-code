#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 5e5+5;

int A[nmax];
ll res = 0;

void f(int l, int r) {
    if (l == r) return;
    else if (r - l == 1) {
        if (A[l] > A[r]) {
            swap(A[l], A[r]);
            res++;
        }
        return;
    }
    f(l, (l+r)/2);
    f((l+r)/2+1, r);
    int i = l, j = (l+r)/2+1;
    int dif = j - i;
    for (; (i <= (l+r)/2) && (j <= r);) {
        if (A[j] < A[i]) {
            res += dif;
            j++;
        }
        else {
            i++;
            dif--;
        }
    }
    sort(A+l, A+r+1);
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", A+i);
    f(0, n-1);
    printf("%lld", res);
    return 0;
}
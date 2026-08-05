#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

int k, A[25];

int f(int idx, int le, int ri) {
    if (k == idx) return min(abs(A[idx]-le), abs(A[idx]-ri));
    if (A[idx] <= le) {
        return f(idx+1, A[idx], ri) + (le-A[idx]);
    }
    if (A[idx] >= ri) {
        return f(idx+1, le, A[idx]) + (A[idx]-ri);
    }
    return min(f(idx+1, A[idx], ri) + (A[idx]-le), f(idx+1, le, A[idx]) + (ri-A[idx]));
}

int main() {
    int n, le, ri; scanf("%d%d%d%d", &n,&le,&ri,&k);
    for (int i=1; i<=k; i++) scanf("%d", A+i);
    printf("%d\n", f(1, min(le,ri), max(le,ri)));
    return 0;
}
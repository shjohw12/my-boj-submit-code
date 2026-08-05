#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e4+5;

int A[nmax];
int main() {
    int k, n;
    scanf("%d%d", &k,&n);
    ll Min = 1, Max = 1;
    for (int i = 0; i < k; i++) {
        int a;
        scanf("%d", &a);
        Max = max(Max, ll(a));
        A[i] = a;
    }
    ll res;
    while (Min < Max) {
        ll mid = (Min + Max) / 2;
        if (mid == Min) {
            res = 0;
            for (int i = 0; i < k; i++) res += A[i] / Max;
            printf("%d", (res >= n) ? Max : Min);
            return 0;
        }
        res = 0;
        for (int i = 0; i < k; i++) res += A[i] / mid;
        if (res < n) Max = mid - 1;
        else Min = mid;
    }
    printf("%lld", Max);
    return 0;
}
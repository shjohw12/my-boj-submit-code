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
    ll Min = 1, Max = INT_MAX;
    for (int i = 0; i < k; i++) {
        int a;
        scanf("%d", &a);
        Max = max(Max, ll(a));
        A[i] = a;
    }
    ll res = 0;
    while (Min < Max) {
        ll mid = (Min + Max) / 2;
        bool exit = (mid == Min) ? true : false;
        res = 0;
        for (int i = 0; i < k; i++) res += A[i] / mid;
        if (res < n) Max = mid - 1;
        else Min = mid;
        if (exit && (mid == Min)) break;
    }
    printf("%lld", Max);
    return 0;
}
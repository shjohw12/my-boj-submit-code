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
    int Min = 1, Max = INT_MAX;
    for (int i = 0; i < k; i++) {
        int a;
        scanf("%d", &a);
        Max = min(Max, a);
        A[i] = a;
    }
    int res = 0;
    for (int i = 0; i < k; i++) res += A[i] / Max;
    if (res >= n) {
        printf("%d", Max);
        return 0;
    }
    while (Min < Max) {
        int mid = (Min + Max) / 2, tmp = mid;
        res = 0;
        for (int i = 0; i < k; i++) res += A[i] / mid;
        if (res < n) Max = mid - 1;
        else Min = mid;
        if (mid == tmp && Min + 1 == Max) break;
    }
    printf("%d", Max);
    return 0;
}
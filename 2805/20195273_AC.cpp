#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e6+5;

int A[nmax];
int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    int Min = 0, Max = 0;
    for (int i = 0; i < n; i++) {
        int a;
        scanf("%d", &a);
        A[i] = a;
        Max = max(Max, a);
    }
    while (Min < Max) {
        int mid = (Min + Max) / 2;
        ll res = 0;
        if (mid == Min) {
            for (int i = 0; i < n; i++) res += (A[i] <= Max) ? 0 : A[i] - Max;
            printf("%d", (res >= m) ? Max : Min);
            return 0;
        }
        for (int i = 0; i < n; i++) res += (A[i] <= mid) ? 0 : A[i] - mid;
        if (res < m) Max = mid - 1;
        else Min = mid;
    }
    printf("%d", Min);
    return 0;
}
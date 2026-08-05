#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 5e3+5;

int A[nmax];
int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    for (int i = 0; i < n; i++) scanf("%d", A+i);
    int l = 0, r = 1e4;
    while (l < r) {
        int mid = (l+r)/2;
        int Min = A[0], Max = A[0];
        int num = 1;
        for (int i = 0; i < n; i++) {
            Min = min(Min, A[i]), Max = max(Max, A[i]);
            if (Max - Min > mid) {
                num++;
                Min = Max = A[i];
            }
        }
        if (num > m) l = mid + 1;
        else r = mid;
    }
    printf("%d", l);
    return 0;
}
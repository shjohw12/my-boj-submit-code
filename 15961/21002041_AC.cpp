#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 3e6+3e3+5;

int A[N];
int Set[3005];
int main() {
    int n, type, k, coupon;
    scanf("%d%d%d%d", &n,&type,&k,&coupon);
    for (int i=0; i<n; i++) scanf("%d", A+i);
    int cur = 0;
    for (int i=0; i<k; i++) {
        if (!(Set[A[n+i]=A[i]]++)) cur++;
    }
    int res = cur + (Set[coupon] ? 0 : 1);
    for (int i=1; i<n; i++) {
        if (!(--Set[A[i-1]])) cur--;
        if (!(Set[A[i-1+k]]++)) cur++;
        res = max(res, cur+(Set[coupon] ? 0 : 1));
    }
    printf("%d\n", res);
    return 0;
}
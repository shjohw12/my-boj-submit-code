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
multiset <int> ms;
set <int> s;
int main() {
    int n, type, k, coupon;
    scanf("%d%d%d%d", &n,&type,&k,&coupon);
    for (int i=0; i<n; i++) scanf("%d", A+i);
    for (int i=0; i<k; i++) {
        ms.insert(A[i]);
        s.insert(A[i]);
        A[n+i] = A[i];
    }
    int cur = s.size();
    int res = ms.count(coupon) ? cur : cur+1;
    for (int i=1; i<n; i++) {
        auto it = ms.find(A[i-1]);
        ms.erase(it);
        if (!ms.count(A[i-1])) cur--;
        if (!ms.count(A[i-1+k])) cur++;
        ms.insert(A[i-1+k]);
        res = max(res, cur + (ms.count(coupon) ? 0 : 1));
    }
    printf("%d\n", res);
    return 0;
}
#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

int n, c, A[35];
vector <int> v1,v2;

void f(int i, int right, int sum, vector <int>& v) {
    if (sum > c) return;
    if (i >= right) {
        v.pb(sum);
        return;
    }
    f(i+1, right, sum+A[i], v);
    f(i+1, right, sum, v);
}

int main() {
    scanf("%d%d", &n,&c);
    for (int i=0; i<n; i++) scanf("%d", A+i);
    f(0, n/2, 0, v1);
    f(n/2, n, 0, v2);
    int res = 0;
    sort(v1.begin(), v1.end());
    sort(v2.begin(), v2.end());
    for (int cur : v1) {
        res += upper_bound(v2.begin(), v2.end(), c-cur) - v2.begin();
    }
    printf("%d\n", res);
    return 0;
}
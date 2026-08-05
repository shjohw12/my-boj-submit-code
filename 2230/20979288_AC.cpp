#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e5+5;
const int inf = 2e9;

int A[N];
int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    for (int i=0; i<n; i++) scanf("%d", A+i);
    sort(A, A+n);
    int le = 0, ri = 0, res = inf;
    while (ri < n) {
        if (A[ri] - A[le] >= m) {
            res = min(res, A[ri]-A[le++]);
        }
        else ri++;
    }
    printf("%d\n", res);
    return 0;
}
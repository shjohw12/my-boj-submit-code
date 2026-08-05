#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e5+5;

int A[N];
int main() {
    int n, s;
    scanf("%d%d", &n,&s);
    for (int i=0; i<n; i++) scanf("%d", A+i);
    int le = 0, ri = 0, sum = A[0], res = n+1;
    while (ri < n) {
        if (sum >= s) {
            res = min(res, ri-le+1);
            sum -= A[le++];
        }
        else {
            sum += A[++ri];
        }
    }
    printf("%d\n", (res > n) ? 0 : res);
    return 0;
}
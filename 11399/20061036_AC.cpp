#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e3+5;

int A[nmax];
int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", A+i);
    sort(A, A+n);
    int res = 0, sum = 0;
    for (int i = 0; i < n; i++) {
        sum += A[i];
        res += sum;
    }
    printf("%d", res);
    return 0;
}
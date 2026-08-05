#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 1e4+5;

int A[nsize];
int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 0; i < n; i++) scanf("%d", A+i);
    int s = 0, e = 0, sum = 0, res = 0;
    while (1) {
        if (sum < m) {
            if (e < n) {
                sum += A[e++];
            }
            else break;
        }
        else {
            if (sum == m) res++;
            sum -= A[s++];
        }
    }
    printf("%d", res);
    return 0;
}
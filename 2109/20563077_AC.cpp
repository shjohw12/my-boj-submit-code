#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e4+5;

pii A[nmax];
int main() {
    int n;
    scanf("%d", &n);
    int day = 0;
    for (int i = 0; i < n; i++) {
        int a, b;
        scanf("%d%d", &a,&b);
        day = max(day, b);
        A[i] = {a, b};
    }
    sort(A, A+n, greater<pii>());
    int i = 0, res = 0;
    while (day > 0) {
        for (int i = 0; i < n; i++) {
            if (A[i].se >= day) {
                res += A[i].fi;
                A[i].se = 0;
                break;
            }
        }
        day--;
    }
    printf("%d", res);
    return 0;
}
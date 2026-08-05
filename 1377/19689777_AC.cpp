#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 5e5+5;
const int inf = 1e9+5;

pii A[nsize];
int main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        int a;
        scanf(" %d", &a);
        A[i] = {a, i};
    }
    sort(A+1, A+n+1);
    int res = 0;
    for (int i = 1; i <= n; i++) {
        if (A[i].second > i) res = max(res, A[i].second - i);
    }
    printf("%d", res+1);
    return 0;
}
#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e6+5;

int A[205];
int main() {
    int n; scanf("%d", &n);
    for (int i=1; i<=n; i++) scanf("%d", A+i);
    vector <int> v; v.pb(A[1]);
    for (int i=2; i<=n; i++) {
        int idx = lower_bound(v.begin(), v.end(), A[i]) - v.begin();
        if (idx == v.size()) v.pb(A[i]);
        else v[idx] = A[i];
    }
    printf("%d\n", n-v.size());
    return 0;
}
#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e3+5;

int A[N][N];
set <int> s;
int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    int le = 0, ri = 0, res;
    for (int i=0; i<n; i++) {
        for (int j=0; j<m; j++) {
            int a;
            scanf("%d", &a);
            s.insert(a);
            ri = max(ri, A[i][j] = a);
        }
        sort(A[i], A[i]+m);
    }
    while (le <= ri) {
        int mid = (le+ri)/2;
        for (int Min : s) {
            int i;
            for (i=0; i<n; i++) {
                int idx = lower_bound(A[i], A[i]+m, Min) - A[i];
                if (idx == m || A[i][idx] > Min + mid) break;
            }
            if (i==n) {
                ri = mid-1;
                res = mid;
                break;
            }
        }
        if (ri >= mid) le = mid+1;
    }
    printf("%d\n", res);
    return 0;
}
#include <bits/stdc++.h>
using namespace std;
#define mp make_pair
typedef pair <int, int> pii;
typedef long long ll;

int n;
ll dp[2000][2000];
int A[2000];
int B[2000];
set <int> s;
map <int, int> m; // <value, bidx>

ll f(int idx, int bidx, ll sum) {
    if (idx == n) return sum;
    if (dp[idx][bidx] >= 0) return sum + dp[idx][bidx];
    int cur = B[bidx];
    int next = A[idx];
    if (cur < next) {
        int b = m[next];
        ll min = f(idx + 1, bidx, sum + next - cur);
        for (int i = bidx + 1; i <= b; i++) {
            ll tmp = f(idx + 1, i, sum + next - B[i]);
            if (tmp < min) min = tmp;
        }
        dp[idx][bidx] = min - sum;
        return min;
    }
    dp[idx][bidx] = f(idx + 1, bidx, sum + cur - next) - sum;
    return sum + dp[idx][bidx];
}

ll revf(int idx, int bidx, ll sum) {
    if (idx == -1) return sum;
    if (dp[idx][bidx] >= 0) return sum + dp[idx][bidx];
    int cur = B[bidx];
    int next = A[idx];
    if (cur < next) {
        int b = m[next];
        ll min = revf(idx - 1, bidx, sum + next - cur);
        for (int i = bidx + 1; i <= b; i++) {
            ll tmp = revf(idx - 1, i, sum + next - B[i]);
            if (tmp < min) min = tmp;
        }
        dp[idx][bidx] = min - sum;
        return min;
    }
    dp[idx][bidx] = revf(idx - 1, bidx, sum + cur - next) - sum;
    return sum + dp[idx][bidx];
}

int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        int t;
        scanf(" %d", &t);
        A[i] = t;
        s.insert(t);
    }
    int bidx = 0;
    set <int>::iterator iter;
    for (iter = s.begin(); iter != s.end(); iter++) {
        B[bidx++] = *iter;
    }
    for (int i = 0; i < bidx; i++) {
        m[B[i]] = i;
    }
    memset(dp, -1, sizeof(dp));
    ll r1 = f(0, 0, 0);
    memset(dp, -1, sizeof(dp));
    ll r2 = revf(n - 1, 0, 0);
    printf("%lld", (r1 < r2) ? r1 : r2);
    return 0;
}
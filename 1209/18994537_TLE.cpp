#include <bits/stdc++.h>
using namespace std;
#define mp make_pair
typedef pair <int, int> pii;
typedef long long ll;

int n;
int A[2000];
pii P[2000];
int Pidx[2000];
ll dp[2000][2000];

ll f(int idx, int pidx, ll sum) {
    if (idx == n) return sum;
    if (dp[idx][pidx] >= 0) return sum + dp[idx][pidx];
    int cur = P[pidx].first;
    int next = A[idx];
    if (cur < next) {
        int nextIdx = Pidx[idx];
        ll min = f(idx + 1, pidx, sum + next - cur);
        for (int i = pidx + 1; i <= nextIdx; i++) {
            ll tmp = f(idx + 1, i, sum + next - P[i].first);
            if (tmp < min) min = tmp;
        }
        return (dp[idx][pidx] = min - sum) + sum;
    }
    return (dp[idx][pidx] = f(idx + 1, pidx, sum + cur - next) - sum) + sum;
}

int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        int t;
        scanf(" %d", &t);
        A[i] = t;
        P[i] = mp(t, i);
    }
    sort(P, P+n);
    for (int i = 0; i < n; i++) {
        pii p = P[i];
        Pidx[p.second] = i;
    }
    memset(dp, -1, sizeof(dp));
    ll r1 = f(0, 0, 0);
    memset(dp, -1, sizeof(dp));
    reverse(A, A+n);
    for (int i = 0; i < n; i++) {
        int t = A[i];
        P[i] = mp(t, i);
    }
    sort(P, P+n);
    for (int i = 0; i < n; i++) {
        pii p = P[i];
        Pidx[p.second] = i;
    }
    ll r2 = f(0, 0, 0);
    printf("%lld", (r1 < r2) ? r1 : r2);
    return 0;
}
#include <bits/stdc++.h>
using namespace std;
#define mp make_pair
typedef pair <int, int> pii;
typedef long long ll;

int n;
int A[2000];
int Bidx[2000];
int B[2000];
map <int, int> m;
ll dp[2000][2000];

ll f(int idx, int bidx, ll sum) {
    if (idx == n) return sum;
    if (dp[idx][bidx] >= 0) return sum + dp[idx][bidx];
    int cur = B[bidx];
    int next = A[idx];
    if (cur < next) {
        int nextIdx = Bidx[idx];
        ll min = f(idx + 1, bidx, sum + next - cur);
        for (int i = bidx + 1; i <= nextIdx; i++) {
            ll tmp = f(idx + 1, i, sum + next - B[i]);
            if (tmp < min) min = tmp;
        }
        return (dp[idx][bidx] = min - sum) + sum;
    }
    return (dp[idx][bidx] = f(idx + 1, bidx, sum + cur - next) - sum) + sum;
}

int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        int t;
        scanf(" %d", &t);
        A[i] = t;
        if (m.find(t) == m.end()) m.insert(mp(t, 0));
    }
    int bidx = 0;
    map <int, int>::iterator iter;
    for (iter = m.begin(); iter != m.end(); iter++) {
        int key = iter -> first;
        B[bidx] = key;
        iter -> second = bidx++;
    }
    for (int i = 0; i < n; i++) {
        int cur = A[i];
        Bidx[i] = m[cur];
    }
    memset(dp, -1, sizeof(dp));
    ll r1 = f(0, 0, 0);
    memset(dp, -1, sizeof(dp));
    reverse(A, A+n);
    reverse(Bidx, Bidx+n);
    ll r2 = f(0, 0, 0);
    printf("%lld", (r1 < r2) ? r1 : r2);
    return 0;
}
#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int inf = 1e18;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    int c,c2; cin>>c>>c2;
    c = abs(c-c2);
    int P[500500], Q[500500];
    for (int i=1; i<=n; i++) cin>>P[i];
    for (int i=1; i<=m; i++) cin>>Q[i];
    sort(Q+1, Q+m+1);
    int res = inf;
    Q[0] = -inf, Q[m+1] = inf;
    for (int i=1; i<=n; i++) {
        int cur = P[i];
        int idx = lower_bound(Q+1, Q+m+1, cur) - Q;
        if (Q[idx] - cur <= res) res = Q[idx] - cur;
        idx = upper_bound(Q+1, Q+m+1, cur) - Q - 1;
        if (abs(Q[idx]-cur) <= res) res = abs(Q[idx]-cur);
    }
    int cnt = 0;
    for (int i=1; i<=n; i++) {
        int cur = P[i];
        int idx = lower_bound(Q+1, Q+m+1, cur+res) - Q;
        if (Q[idx] == cur+res) {
            cnt++;
        }
        if (!res) continue;
        idx = lower_bound(Q+1, Q+m+1, cur-res) - Q;
        if (Q[idx] == cur-res) {
            cnt++;
        }
    }
    cout << c + res << ' ' << cnt << '\n';
    return 0;
}
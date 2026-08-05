#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,k; cin>>n>>k;
    int A[105], getidx[105];
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        getidx[A[i]] = i;
    }
    int cnt = 0;
    while (1) {
        if (count(A+1, A+n+1, 0LL) == n) break;
        vector<int> v;
        v.pb(0);
        vector<int> par(n+5, -1);
        for (int i=1; i<=n; i++) {
            if (!A[i]) continue;
            auto it = lower_bound(ahen(v), A[i]);
            if (it == v.end()) {
                par[A[i]] = v.back();
                v.pb(A[i]);
            }
            else {
                par[A[i]] = *(it-1);
                *it = min(*it, A[i]);
            }
        }
        int cur = v.back();
        while (cur) {
            A[getidx[cur]] = 0;
            cur = par[cur];
        }
        cnt++;
    }
    cout << (cnt <= k ? "YES" : "NO") << '\n';
    return 0;
}
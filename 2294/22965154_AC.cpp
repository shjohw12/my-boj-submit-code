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
    int A[105];
    for (int i=1; i<=n; i++) cin>>A[i];
    vector<int> cnt(10010, 10010);
    queue<int> q;
    q.push(0);
    cnt[0] = 0;
    vector<bool> inq(10010, false);
    while (zmrl(q)) {
        int cur = q.front(); q.pop();
        inq[cur] = false;
        for (int i=1; i<=n; i++) {
            if (cur+A[i] > 10000) continue;
            if (cnt[cur+A[i]] > cnt[cur] + 1) {
                cnt[cur+A[i]] = cnt[cur] + 1;
                if (!inq[cur+A[i]]) {
                    q.push(cur+A[i]);
                    inq[cur+A[i]] = true;
                }
            }
        }
    }
    cout << (cnt[k] > 10000 ? -1 : cnt[k]) << '\n';
    return 0;
}
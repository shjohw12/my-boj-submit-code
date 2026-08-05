#include<bits/stdc++.h>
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
    int n; cin>>n;
    pii A[200200];
    for (int i=1; i<=n; i++) cin>>A[i].fi>>A[i].se;
    sort(A+1, A+n+1);
    priority_queue<int, vector<int>, greater<int> > pq;
    int res = 1; pq.push(A[1].se);

    for (int i=2; i<=n; i++) {
        if (pq.top() <= A[i].fi) {
            pq.pop();
            pq.push(A[i].se);
        }
        else {
            res++;
            pq.push(A[i].se);
        }
    }

    cout << res << '\n';

    return 0;
}
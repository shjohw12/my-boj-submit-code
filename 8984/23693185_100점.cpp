#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int tmax[100100], dmax[100100];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,L; cin>>n>>L;
    pii A[100100];
    vector<int> T,D;
    for (int i=1; i<=n; i++) {
        cin>>A[i].fi>>A[i].se;
        T.pb(A[i].fi); D.pb(A[i].se);
    }
    sort(A+1, A+n+1);
    sort(ahen(T)); sort(ahen(D));
    T.erase(unique(ahen(T)), T.end());
    D.erase(unique(ahen(D)), D.end());

    int res = 0;

    for (int i=1; i<=n; i++) {
        int ti = lower_bound(ahen(T), A[i].fi) - T.begin();
        int di = lower_bound(ahen(D), A[i].se) - D.begin();
        int len = L + abs(A[i].fi-A[i].se);
        int tt = max(tmax[ti], dmax[di]+len);
        int dd = max(dmax[di], tmax[ti]+len);
        res = max(res, max(tmax[ti]=max(tmax[ti], tt), dmax[di]=max(dmax[di], dd)));
    }

    cout << res << '\n';
    return 0;
}
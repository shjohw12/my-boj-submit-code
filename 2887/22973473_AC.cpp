#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
using pp = pair<int, pii>;

int Set[100100];

int Find(int x) {
    return Set[x] == x ? x : Set[x] = Find(Set[x]);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    pp A[100100];
    vector<pii> X,Y,Z;
    for (int i=1; i<=n; i++) {
        int x,y,z; cin>>x>>y>>z;
        A[i] = {x, {y,z}};
        Set[i] = i;
    }
    for (int i=1; i<=n; i++) {
        X.pb({A[i].fi, i});
        Y.pb({A[i].se.fi, i});
        Z.pb({A[i].se.se, i});
    }
    sort(ahen(X));
    sort(ahen(Y));
    sort(ahen(Z));
    priority_queue<pp, vector<pp>, greater<pp> > pq;
    for (int i=0; i<n-1; i++) {
        pq.push({X[i+1].fi-X[i].fi, {X[i].se, X[i+1].se}});
        pq.push({Y[i+1].fi-Y[i].fi, {Y[i].se, Y[i+1].se}});
        pq.push({Z[i+1].fi-Z[i].fi, {Z[i].se, Z[i+1].se}});
    }
    int nn = n-1, res = 0;
    while (nn) {
        pp cur = pq.top(); pq.pop();
        int a = Find(cur.se.fi), b = Find(cur.se.se);
        if (a == b) continue;
        res += cur.fi;
        Set[a] = b;
        nn--;
    }
    cout << res << '\n';
    return 0;
}
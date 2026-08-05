#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair <int, int>;

pii A[1001000];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        int a,b; cin>>a>>b;
        if (a>b) swap(a,b);
        A[i] = {a, b};
    }
    sort(A+1, A+n+1);
    int res = 0, le = A[1].fi, ri = A[1].se;
    for (int i=2; i<=n; i++) {
        if (A[i].fi > ri) {
            res += ri - le;
            le = A[i].fi, ri = A[i].se;
        }
        else ri = max(ri, A[i].se);
    }
    cout << res + ri - le << '\n';
    return 0;
}
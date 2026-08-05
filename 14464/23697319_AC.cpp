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
    int c,n; cin>>c>>n;
    multiset<int> ms;
    for (int i=1; i<=c; i++) {
        int a; cin>>a;
        ms.insert(a);
    }
    pii A[20020];
    for (int i=1; i<=n; i++) cin>>A[i].se>>A[i].fi;
    sort(A+1, A+n+1);
    int res = 0;
    for (int i=1; i<=n; i++) {
        auto it = ms.lower_bound(A[i].se);
        if (it != ms.end() && *it <= A[i].fi) {
            res++;
            ms.erase(it);
        }
    }
    cout << res << '\n';
    return 0;
}
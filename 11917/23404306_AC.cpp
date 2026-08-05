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
    int A[50050];
    vector<int> V;
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        V.pb(A[i]);
    }
    int m; cin>>m;
    if (m<=n) {
        cout<<A[m]<<'\n';
        return 0;
    }
    sort(ahen(V));
    V.erase(unique(ahen(V)), V.end());
    int x = zmrl(V);
    auto it = lower_bound(ahen(V), x);
    if (it == V.end()) {
        cout << x+m-n-1 << '\n';
        return 0;
    }
    cout << min(x+m-n-1, *it) << '\n';
    return 0;
}
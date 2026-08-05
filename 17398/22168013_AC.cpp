#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

bool rmv[100100];
pii edge[100100];
int Set[100100], setnum[100100];

int Find(int a) {
    return Set[a] == a ? a : Set[a] = Find(Set[a]);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m,k; cin>>n>>m>>k;
    for (int i=1; i<=m; i++) {
        int a,b; cin>>a>>b;
        edge[i] = {a, b};
    }
    vector<int> v;
    while (k--) {
        int a; cin>>a;
        v.pb(a);
        rmv[a] = true;
    }
    for (int i=1; i<=n; i++) {
        Set[i] = i;
        setnum[i] = 1;
    }
    for (int i=1; i<=m; i++) {
        if (rmv[i]) continue;
        int a = edge[i].fi, b = edge[i].se;
        a = Find(a), b = Find(b);
        if (a != b) {
            setnum[b] += setnum[a];
            Set[a] = b;
        }
    }
    int res = 0;
    for (int i=v.size()-1; i>=0; i--) {
        int a = edge[v[i]].fi, b = edge[v[i]].se;
        a = Find(a), b = Find(b);
        if (a != b) {
            res += setnum[a]*setnum[b];
            setnum[b] += setnum[a];
            Set[a] = b;
        }
    }
    cout << res << '\n';
    return 0;
}
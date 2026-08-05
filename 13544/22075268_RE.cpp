#include <bits/stdc++.h>
#define int long long
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair <int, int>;

int n;
vector <int> tree[100100];

int solve(int le, int ri, int val) {
    int ret = 0;
    for (le+=n-1, ri+=n-1; le<=ri; le/=2, ri/=2) {
        if (le&1) {
            ret += tree[le].size() - (upper_bound(all(tree[le]), val) - tree[le].begin());
            le++;
        }
        if (!(ri&1)) {
            ret += tree[ri].size() - (upper_bound(all(tree[ri]), val) - tree[ri].begin());
            ri--;
        }
    }
    return ret;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin>>n;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        tree[n+i-1].pb(a);
    }
    for (int i=n-1; i>0; i--) {
        tree[i].resize(tree[i*2].size()+tree[i*2+1].size());
        merge(all(tree[i*2]), all(tree[i*2+1]), tree[i].begin());
    }
    int ans = 0, m; cin>>m;
    while (m--) {
        int a,b,c; cin>>a>>b>>c;
        a^=ans, b^=ans, c^=ans;
        cout << (ans=solve(a, b, c)) << '\n';
    }
    return 0;
}
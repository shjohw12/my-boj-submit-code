#include <bits/stdc++.h>
#define int long long
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int inf = 1e9;

int n;
vector<int> tree[200200];

int solve(int le, int ri, int val) {
    int ret = 0;
    for (le+=n-1, ri+=n-1; le<=ri; le/=2, ri/=2) {
        if (le&1) {
            ret += lower_bound(tree[le].begin(), tree[le].end(), val) - tree[le].begin();
            le++;
        }
        if (!(ri&1)) {
            ret += lower_bound(tree[ri].begin(), tree[ri].end(), val) - tree[ri].begin();
            ri--;
        }
    }
    return ret;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int m; cin>>n>>m;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        tree[n+i-1].pb(a);
    }
    for (int i=n-1; i>0; i--) {
        tree[i].resize(tree[i*2].size()+tree[i*2+1].size());
        merge(all(tree[i*2]), all(tree[i*2+1]), tree[i].begin());
    }
    while (m--) {
        int a,b,k; cin>>a>>b>>k;
        int le = -inf, ri = inf, res;
        while (le <= ri) {
            int mid = (le+ri)/2;
            int cnt = solve(a, b, mid);
            if (cnt >= k) {
                ri = mid-1;
            }
            else {
                le = mid+1;
                res = mid;
            }
        }
        cout << res << '\n';
    }
    return 0;
}
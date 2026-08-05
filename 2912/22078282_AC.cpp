#include <bits/stdc++.h>
#define int long long
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair <int, int>;

int n;
vector <int> idx[10010], tree[600600];
set <int> tmp;

void solve(int le, int ri) {
    for (le+=n-1, ri+=n-1; le<=ri; le/=2, ri/=2) {
        if (le&1) {
            if (tree[le].size() == 1) {
                tmp.insert(tree[le][0]);
                le++;
                continue;
            }
            int sz = tree[le].size()-1;
            if (tree[le][sz/2] == tree[le][sz/2+1]) {
                tmp.insert(tree[le][sz/2]);
            }
            le++;
        }
        if (!(ri&1)) {
            if (tree[ri].size() == 1) {
                tmp.insert(tree[ri][0]);
                ri--;
                continue;
            }
            int sz = tree[ri].size()-1;
            if (tree[ri][sz/2] == tree[ri][sz/2+1]) {
                tmp.insert(tree[ri][sz/2]);
            }
            ri--;
        }
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int k; cin>>n>>k;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        idx[a].pb(i);
        tree[n+i-1].pb(a);
    }
    for (int i=n-1; i>0; i--) {
        tree[i].resize(tree[i*2].size()+tree[i*2+1].size());
        merge(all(tree[i*2]), all(tree[i*2+1]), tree[i].begin());
    }
    int m; cin>>m;
    while (m--) {
        int a,b; cin>>a>>b;
        tmp.clear();
        solve(a, b);
        bool flag = false;
        int val;
        for (const auto &cur : tmp) {
            int cnt = upper_bound(idx[cur].begin(), idx[cur].end(), b) - lower_bound(idx[cur].begin(), idx[cur].end(), a);
            if (cnt > (b-a+1)/2) {
                flag = true;
                val = cur;
                break;
            }
        }
        if (flag) cout << "yes " << val << '\n';
        else cout << "no" << '\n';
    }
    return 0;
}
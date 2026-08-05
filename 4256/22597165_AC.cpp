#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int pre[1010], in[1010];
pii chd[1010];

void dfs(int prele, int preri, int inle, int inri) {
    if (prele == preri) return;
    int root = pre[prele];
    for (int i=inri;; i--) {
        if (in[i] == root) {
            if (inle <= i-1) {
                chd[root].fi = pre[prele+1];
                dfs(prele+1, prele+i-inle, inle, i-1);
            }
            if (i+1 <= inri) {
                chd[root].se = pre[prele+i-inle+1];
                dfs(prele+i-inle+1, preri, i+1, inri);
            }
            return;
        }
    }
}

void dfs2(int cur) {
    if (chd[cur].fi) dfs2(chd[cur].fi);
    if (chd[cur].se) dfs2(chd[cur].se);
    cout << cur << ' ';
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int n; cin>>n;
        for (int i=1; i<=n; i++) chd[i] = {0, 0};
        for (int i=1; i<=n; i++) cin>>pre[i];
        for (int i=1; i<=n; i++) cin>>in[i];
        dfs(1, n, 1, n);
        dfs2(pre[1]);
        cout << '\n';
    }
    return 0;
}
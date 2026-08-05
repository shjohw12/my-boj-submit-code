#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int rt;

struct Node {
    int l, r, i;
    bool operator< (const Node &o) const {
        return (l/rt != o.l/rt ? l/rt < o.l/rt : r < o.r);
    }
};

int A[100100], cnt[1000100], res[100100];
Node query[100100];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    rt = sqrt(n);
    for (int i=1; i<=n; i++) cin>>A[i];
    int m; cin>>m;
    for (int i=1; i<=m; i++) {
        int a,b; cin>>a>>b;
        query[i] = {a, b, i};
    }
    sort(query+1, query+m+1);
    int le = 1, ri = 0, cur = 0;
    for (int i=1; i<=m; i++) {
        while (query[i].l < le) {
            if (++cnt[A[--le]] == 1) cur++;
        }
        while (query[i].l > le) {
            if (--cnt[A[le++]] == 0) cur--;
        }
        while (query[i].r > ri) {
            if (++cnt[A[++ri]] == 1) cur++;
        }
        while (query[i].r < ri) {
            if (--cnt[A[ri--]] == 0) cur--;
        }
        res[query[i].i] = cur;
    }
    for (int i=1; i<=m; i++) cout << res[i] << '\n';
    return 0;
}
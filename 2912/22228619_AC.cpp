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

int A[300300], cnt[10010], res[10010];
Node query[10010];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    rt = sqrt(n);
    for (int i=1; i<=n; i++) cin>>A[i];
    cin>>m;
    for (int i=1; i<=m; i++) {
        int a,b; cin>>a>>b;
        query[i] = {a, b, i};
    }
    sort(query+1, query+m+1);
    int le = 1, ri = 0;
    for (int i=1; i<=m; i++) {
        while (query[i].l < le) {
            cnt[A[--le]]++;
        }
        while (query[i].l > le) {
            cnt[A[le++]]--;
        }
        while (query[i].r < ri) {
            cnt[A[ri--]]--;
        }
        while (query[i].r > ri) {
            cnt[A[++ri]]++;
        }
        bool flag = false;
        for (int j=1; j<=10000; j++) {
            if (cnt[j] > (ri-le+1)/2) {
                flag = true;
                res[query[i].i] = j;
                break;
            }
        }
    }
    for (int i=1; i<=m; i++) {
        if (res[i]) {
            cout << "yes " << res[i] << '\n';
        }
        else cout << "no" << '\n';
    }
    return 0;
}
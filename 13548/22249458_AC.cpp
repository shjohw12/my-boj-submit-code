#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int rt = 333;

struct Node {
    int l, r, i;
    bool operator< (const Node &o) const {
        return l/rt != o.l/rt ? l/rt < o.l/rt : r < o.r;
    }
};

int A[100100], cnt[100100], anscnt[100100], block[rt];
Node query[100100];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    int m; cin>>m;
    for (int i=1; i<=m; i++) {
        int a,b; cin>>a>>b;
        query[i] = {a, b, i};
    }
    sort(query+1, query+m+1);
    int result[100100];
    int le = 1, ri = 0;
    for (int i=1; i<=m; i++) {
        while (query[i].l < le) {
            le--;
            int &cur = cnt[A[le]];
            anscnt[cur]--;
            block[cur/rt]--;
            anscnt[++cur]++;
            block[cur/rt]++;
        }
        while (query[i].r > ri) {
            ri++;
            int &cur = cnt[A[ri]];
            anscnt[cur]--;
            block[cur/rt]--;
            anscnt[++cur]++;
            block[cur/rt]++;
        }
        while (query[i].l > le) {
            int &cur = cnt[A[le]];
            anscnt[cur]--;
            block[cur/rt]--;
            anscnt[--cur]++;
            block[cur/rt]++;
            le++;
        }
        while (query[i].r < ri) {
            int &cur = cnt[A[ri]];
            anscnt[cur]--;
            block[cur/rt]--;
            anscnt[--cur]++;
            block[cur/rt]++;
            ri--;
        }
        int a = n/rt;
        while (a && block[a] == 0) a--;
        a = min(a*rt+rt-1, n);
        while (1) {
            if (anscnt[a]) break;
            else a--;
        }
        result[query[i].i] = a;
    }
    for (int i=1; i<=m; i++) cout << result[i] << '\n';
    return 0;
}
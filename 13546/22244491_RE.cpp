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

int A[100100], cnt[100100], block[350], res[100100];
Node query[100100];
deque<int> dq[100100];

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
            le--;
            int prev = dq[A[le]].size() ? dq[A[le]].back() - dq[A[le]].front() : -1;
            if (prev >= 0) {
                cnt[prev]--;
                block[prev/rt]--;
            }
            dq[A[le]].push_front(le);
            int cur = dq[A[le]].back() - dq[A[le]].front();
            cnt[cur]++;
            block[cur/rt]++;
        }
        while (query[i].l > le) {
            int prev = dq[A[le]].back() - dq[A[le]].front();
            cnt[prev]--;
            block[prev/rt]--;
            dq[A[le]].pop_front();
            int cur = dq[A[le]].size() ? dq[A[le]].back() - dq[A[le]].front() : -1;
            if (cur >= 0) {
                cnt[cur]++;
                block[cur/rt]++;
            }
            le++;
        }
        while (query[i].r > ri) {
            ri++;
            int prev = dq[A[ri]].size() ? dq[A[ri]].back() - dq[A[ri]].front() : -1;
            if (prev >= 0) {
                cnt[prev]--;
                block[prev/rt]--;
            }
            dq[A[ri]].push_back(ri);
            int cur = dq[A[ri]].back() - dq[A[ri]].front();
            cnt[cur]++;
            block[cur/rt]++;
        }
        while (query[i].r < ri) {
            int prev = dq[A[ri]].back() - dq[A[ri]].front();
            cnt[prev]--;
            block[prev/rt]--;
            dq[A[ri]].pop_back();
            int cur = dq[A[ri]].size() ? dq[A[ri]].back() - dq[A[ri]].front() : -1;
            if (cur >= 0) {
                cnt[cur]++;
                block[cur/rt]++;
            }
            ri--;
        }
        int a = (n-1)/rt;
        while (block[a] == 0) a--;
        a = min(a*rt+rt-1, n-1);
        while (1) {
            if (cnt[a]) break;
            else a--;
        }
        res[query[i].i] = a;
    }
    for (int i=1; i<=m; i++) cout << res[i] << '\n';
    return 0;
}
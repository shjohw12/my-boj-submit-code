#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int inf = 1e9, bias = 1e5;

int tree[200200<<2], lazy[200200<<2];

void prop(int node, int st, int en) {
    if (!lazy[node]) return;
    tree[node] = lazy[node];
    if (st != en) {
        lazy[node<<1] = lazy[node<<1|1] = lazy[node];
    }
    lazy[node] = 0;
}

void update(int node, int st, int en, int le, int ri, int val) {
    prop(node, st, en);
    if (st > ri || en < le || le > ri) return;
    if (le <= st && en <= ri) {
        tree[node] = val;
        if (st != en) {
            lazy[node<<1] = lazy[node<<1|1] = val;
        }
        return;
    }
    update(node<<1, st, st+en>>1, le, ri, val);
    update(node<<1|1, (st+en>>1)+1, en, le, ri, val);
    tree[node] = min(tree[node<<1], tree[node<<1|1]);
}

int solve(int node, int st, int en, int le, int ri) {
    prop(node, st, en);
    if (st > ri || en < le || le > ri) return inf;
    if (le <= st && en <= ri) return tree[node];
    return min(solve(node<<1, st, st+en>>1, le, ri), solve(node<<1|1, (st+en>>1)+1, en, le, ri));
}


signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,s; cin>>n>>s;
    pii A[50050];
    for (int i=1; i<=n; i++) cin>>A[n+1-i].fi>>A[n+1-i].se;
    int dp[50050][2];
    update(1, 0, bias<<1, 0, bias<<1, n+1);
    for (int i=n; i>=1; i--) {
        int le = A[i].fi+bias, ri = A[i].se+bias;
        int idx = solve(1, 0, bias<<1, le, le);
        if (idx == n+1) dp[i][0] = abs(A[i].fi);
        else dp[i][0] = min(dp[idx][0]+A[i].fi-A[idx].fi, dp[idx][1]+A[idx].se-A[i].fi);
        idx = solve(1, 0, bias<<1, ri, ri);
        if (idx == n+1) dp[i][1] = abs(A[i].se);
        else dp[i][1] = min(dp[idx][0]+A[i].se-A[idx].fi, dp[idx][1]+A[idx].se-A[i].se);
        update(1, 0, bias<<1, le, ri, i);
    }
    cout<<min(dp[1][0] + s - A[1].fi, dp[1][1] + A[1].se - s)<<'\n';
    return 0;
}
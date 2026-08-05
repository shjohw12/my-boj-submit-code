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
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int root[30303];

int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m,k; cin>>n>>m>>k;
    int A[30303]; int Cnt[30303];
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        root[i] = i;
        Cnt[i] = 1;
    }
    while (m--) {
        int a,b; cin>>a>>b;
        int fa=Find(a), fb=Find(b);
        if (fa==fb) continue;
        root[fa] = fb;
        Cnt[fb] += Cnt[fa];
        A[fb] += A[fa];
    }
    vector<bool> flag(n+5, false);
    vector<pii> v;
    v.pb(mp(0,0));
    for (int i=1; i<=n; i++) {
        int f = Find(i);
        if (flag[f]) continue;
        flag[f] = true;
        v.pb(mp(Cnt[f], A[f]));
    }
    int sz = zmrl(v)-1;
    int dp[3030];
    memset(dp, 0, sizeof(dp));
    for (int i=1; i<=sz; i++) {
        for (int j=k-1; j>=v[i].fi; j--) {
            dp[j] = max(dp[j], dp[j-v[i].fi]+v[i].se);
        }
    }
    cout<<dp[k-1]<<'\n';
    return 0;
}
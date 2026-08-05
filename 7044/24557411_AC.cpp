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
using pp = pair<int, pii>;

int root[1010];

int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    for (int i=1; i<=n; i++) root[i] = i;
    pp A[20020];
    for (int i=1; i<=m; i++) {
        cin>>A[i].se.fi>>A[i].se.se>>A[i].fi;
    }
    sort(A+1, A+m+1, greater<pp>());
    int res = 0, cnt = 0;
    for (int i=1; i<=m&&cnt<n-1; i++) {
        int a = Find(A[i].se.fi), b = Find(A[i].se.se);
        if (a==b) continue;
        root[a] = b;
        res += A[i].fi;
        cnt++;
    }
    cout<<(cnt==n-1 ? res : -1)<<'\n';
    return 0;
}
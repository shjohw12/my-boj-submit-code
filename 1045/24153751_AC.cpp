#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

int root[55];

int Find(int x) {
    return x == root[x] ? x : root[x] = Find(root[x]);
}


signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    char A[55][55];
    for (int i=0; i<n; i++) {
        cin>>A[i];
        root[i] = i;
    }
    vector<pii> edge;
    for (int i=0; i<n-1; i++) {
        for (int j=i+1; j<n; j++) {
            if (A[i][j]=='Y') edge.pb(mp(i,j));
        }
    }
    sort(ahen(edge));
    vector<int> res(n, 0);
    vector<pii> t;
    int cnt=0;
    for (auto &cur: edge) {
        int a = Find(cur.fi), b = Find(cur.se);
        if (a != b) {
            root[a] = b;
            res[cur.fi]++; res[cur.se]++;
            cnt++;
            if (!--m) break;
        }
        else {
            t.pb(cur);
        }
    }
    if (cnt<n-1) {
        cout<<-1<<'\n';
        return 0;
    }
    if (m>0) {
        for (auto &cur : t) {
            res[cur.fi]++; res[cur.se]++;
            if (!--m) break;
        }
    }
    if (m>0) {
        cout<<-1<<'\n';
        return 0;
    }
    for (int i=0; i<n; i++) cout<<res[i]<<' ';
    cout<<'\n';
    return 0;
}
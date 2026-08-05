#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[300300];
int adj[300300];
int root[300300];
pi query[300300];
bool visited[300300];

int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        adj[i] = A[i];
    }
    int q; cin>>q;
    for (int i=1; i<=q; i++) {
        cin>>query[i].x>>query[i].y;
        if (query[i].x == 2) {
            adj[query[i].y] = 0;
        }
    }

    vector<int> res;
    for (int i=1; i<=n; i++) root[i] = i;

    vector<bool> chk(n+5, 0);

    for (int i=1; i<=n; i++) {
        if (adj[i]==0) continue;
        int nxt = adj[i];
        int f = Find(nxt);
        if (i == f) {
            chk[i] = 1;
        }
        else {
            root[i] = f;
        }
    }

    // for (int i=1; i<=n; i++) printf("root[%lld] : %lld\n", i, root[i]);

    for (int i=q; i; i--) {
        if (query[i].x == 1) {
            int f = Find(query[i].y);
            // printf("%lld %lld\n", query[i].y, f);
            if (chk[f]) res.pb(-1);
            else res.pb(f);
        }
        else {
            int cur = query[i].y;
            int nxt = A[cur];
            int f = Find(nxt);
            if (cur == f) {
                chk[cur] = 1;
            }
            else {
                root[cur] = f;
            }
        }
    }

    reverse(all(res));

    for (auto &i : res) {
        if (i == -1) cout<<"CIKLUS"<<'\n';
        else cout<<i<<'\n';
    }
    return 0;
}
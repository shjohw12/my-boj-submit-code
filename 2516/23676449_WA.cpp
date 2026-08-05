#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

vector<int> adj[100100];
bool place[100100];

void dfs(int cur) {
    int cnt=0, op=0;
    for (auto &nxt : adj[cur]) {
        if (place[cur]^place[nxt]) op=nxt;
        else cnt++;
    }
    if (cnt==2) {
        place[cur] = !place[cur];
        if (op) dfs(op);
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        int m; cin>>m;
        while (m--) {
            int a; cin>>a;
            adj[i].pb(a);
        }
    }
    place[1] = true;
    for (int i=2; i<=n; i++) dfs(i);
    dfs(1);
    vector<int> v[2];
    for (int i=1; i<=n; i++) {
        if (place[i]) v[1].pb(i);
        else v[0].pb(i);
    }

    for (int i=0; i<=1; i++) {
        cout<<zmrl(v[i])<< ' ';
        for (auto &cur : v[i]) {
            cout<<cur<< ' ';
        }
        cout<<'\n';
    }

    return 0;
}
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

int n;
bitset<1010> adj[1010];
int deg[1010];
vector<int> res;

void dfs(int cur) {
    for (int i=1; i<=n&&deg[cur]; i++) {
        if (adj[cur][i]) {
            adj[cur][i] = adj[i][cur] = false;
            deg[cur]--; deg[i]--;
            dfs(i);
        }
    }
    res.pb(cur);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin>>n;
    for (int i=1; i<=n; i++) {
        int d = 0;
        for (int j=1; j<=n; j++) {
            int a; cin>>a;
            if (a) {
                adj[i][j] = true;
                d++;
            }
        }
        if (d&1) {
            cout<<-1<<'\n';
            return 0;
        }
        deg[i] = d;
    }
    dfs(1);
    for (int i=1; i<=n; i++) {
        if (deg[i]) {
            cout<<-1<<'\n';
            return 0;
        }
    }
    for (auto &cur : res) cout<<cur<<' ';
    cout<<'\n';
    return 0;
}
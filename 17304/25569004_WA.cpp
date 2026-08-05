#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int n,m;
int mA[200200], B[200200], mB[200200], lv[200200], work[200200];
vector<int> adj[200200];
bool visited[200200];

void bfs() {
    memset(lv, -1, sizeof lv);
    queue<int> q;
    for (int i=1; i<=n; i++) {
        if (mA[i] != -1) continue;
        lv[i] = 0;
        q.push(i);
    }
    while (zmrl(q)) {
        int cur = q.front(); q.pop();
        for (auto &nxt : adj[cur]) {
            if (mB[nxt] == -1 || lv[mB[nxt]] != -1) continue;
            lv[mB[nxt]] = lv[cur] + 1;
            q.push(mB[nxt]);
        }
    }
}

bool dfs(int cur) {
    for (int &i=work[cur]; i<zmrl(adj[cur]); i++) {
        int nxt = adj[cur][i];
        if ( mB[nxt] == -1 || ( lv[mB[nxt]] == lv[cur]+1 && dfs(mB[nxt]) ) ) {
            mA[cur] = nxt;
            mB[nxt] = cur;
            return true;
        }
    }
    return false;
}

bool dfs2(int cur) {
    visited[cur] = true;
    for (auto &nxt : adj[cur]) {
        if (visited[mB[nxt]] || mB[nxt] != -1) continue;
        if (B[ mA[B[nxt]] ] != cur || dfs2(mB[nxt])) {
            int prv = mA[cur];
            mB[prv] = -1;
            mA[cur] = nxt;
            mB[nxt] = cur;
            visited[cur] = false;
            return true;
        }
    }
    return visited[cur] = false;
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    cin>>n>>m;
    for (int i=1; i<=m; i++) {
        int a,b; cin>>a>>b;
        if (a==b) continue;
        adj[b].pb(i);
        B[i] = a;
    }
    memset(mA, -1, sizeof mA);
    memset(mB, -1, sizeof mB);
    int res = 0;
    while (1) {
        bfs();
        int ret = 0;
        memset(work, 0, sizeof work);
        for (int i=1; i<=n; i++) {
            if (mA[i] != -1) continue;
            if (dfs(i)) ret++;
        }
        if (!ret) break;
        res += ret;
    }
    if (res != n) {
        cout<<"NO"<<'\n';
        return 0;
    }
    bool yes = true;
    for (int i=1; i<=n; i++) {
        int a = B[mA[i]];
        if (B[mA[a]] == i) {
            if (dfs2(i) || dfs2(a)) continue;
            yes = false;
            break;
        }
    }
    cout<<(yes ? "YES" : "NO")<<'\n';
    return 0;
}
#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int N = 1010;

int n;
int mA[N], mB[N], lv[N], work[N];
vector<int> adj[N];
vector<int> adj2[N<<1];
int pre[N<<1], post[N<<1];
int num;

void dfs2(int cur) {
    pre[cur] = ++num;
    for (auto &nxt : adj2[cur]) {
        if (!post[nxt] && pre[nxt]) {
            cout<<-1<<'\n';
            exit(0);
        }
        if (!pre[nxt]) dfs2(nxt);
    }
    post[cur] = ++num;
}


void bfs() {
    memset(lv, -1, sizeof lv);
    queue<int> q;
    for (int i=1; i<=n; i++) {
        if (mA[i] != -1) continue;
        lv[i] = 0;
        q.push(i);
    }
    while (sz(q)) {
        int cur = q.front(); q.pop();
        for (auto &nxt : adj[cur]) {
            if (mB[nxt] == -1 || lv[mB[nxt]] != -1) continue;
            lv[mB[nxt]] = lv[cur] + 1;
            q.push(mB[nxt]);
        }
    }
}

bool dfs(int cur) {
    for (int &i=work[cur]; i<sz(adj[cur]); i++) {
        int nxt = adj[cur][i];
        if ( mB[nxt] == -1 || ( lv[mB[nxt]] == lv[cur]+1 && dfs(mB[nxt]) ) ) {
            mA[cur] = nxt;
            mB[nxt] = cur;
            return true;
        }
    }
    return false;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>n;
    for (int i=1; i<=n; i++) {
        int k; cin>>k;
        while (k--) {
            int a; cin>>a;
            adj[i].pb(a);
        }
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
            if (dfs(i)) ++ret;
        }
        if (!ret) break;
        res += ret;
    }
    if (res != n) {
        cout<<-1<<'\n';
        return 0;
    }
    for (int i=1; i<=n; i++) {
        for (auto &j : adj[i]) {
            if (mA[i] == j) {
                adj2[i].pb(j+n);
            }
            else {
                adj2[j+n].pb(i);
            }
        }
    }
    for (int i=1; i<=n<<1; i++) {
        if (!pre[i]) dfs2(i);
    }
    cout<<1<<'\n';
    for (int i=1; i<=n; i++) cout<<mA[i]<<' ';
    cout<<'\n';
    return 0;
}
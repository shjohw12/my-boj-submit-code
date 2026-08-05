#include<bits/stdc++.h>
#define int long long
#define double long double
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int N = 10010;

int n,m;
int mA[N], mB[N], lv[N], work[N];
vector<int> adj[N];
set<int> block[N];

void bfs() {
    memset(lv, -1, sizeof(int)*N);
    queue<int> q;
    for (int i=0; i<n*m; i++) {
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
    cin>>n>>m;
    int l; cin>>l;
    while (l--) {
        int st,en; cin>>st>>en;
        --st; --en;
        if ((en/m + en%m)%2==0) swap(st,en);
        block[st].insert(en);
    }
    for (int i=0; i<n; i++) {
        for (int j=0; j<m; j++) {
            if ((i+j)%2) continue;
            int st = i*m + j;
            if (j!=0 && !block[st].count(st-1)) adj[st].pb(st-1);
            if (j!=m-1 && !block[st].count(st+1)) adj[st].pb(st+1);
            if (i!=0 && !block[st].count(st-m)) adj[st].pb(st-m);
            if (i!=n-1 && !block[st].count(st+m)) adj[st].pb(st+m);
        }
    }

    memset(mA, -1, sizeof(int)*N);
    memset(mB, -1, sizeof(int)*N);

    int cnt = 0;
    while (1) {
        bfs();
        int ret = 0;
        memset(work, 0, sizeof(int)*N);
        for (int i=0; i<n*m; i++) {
            if (mA[i] != -1) continue;
            if (dfs(i)) ++ret;
        }
        if (!ret) break;
        cnt += ret;
    }
    assert(cnt == n*m/2);

    for (int i=0; i<n; i++) {
        for (int j=0; j<m; j++) {
            if ((i+j)%2) continue;
            int st = i*m + j;
            int en = mA[st];
            cout<<++st<<' '<<++en<<'\n';
        }
    }

    return 0;
}
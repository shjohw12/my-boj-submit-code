#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

using ti = tuple<int,int,int>;

char A[55][55];
vector<ti> ga;
vector<ti> se;

const int N = 2525;

int match[N], lv[N], work[N];
vector<int> source;
vector<int> adj[N];

bool bfs() {
    memset(lv, -1, sizeof lv);
    queue<int> q;
    for (auto &i : source) {
        if (match[i] != -1) continue;
        lv[i] = 0;
        q.push(i);
    }
    bool ret = 0;
    while (sz(q)) {
        int cur = q.front(); q.pop();
        for (auto &nxt : adj[cur]) {
            if (match[nxt] == -1) ret = 1;
            else if (lv[match[nxt]] == -1) {
                lv[match[nxt]] = lv[cur] + 1;
                q.push(match[nxt]);
            }
        }
    }
    return ret;
}

bool dfs(int cur) {
    for (int &i=work[cur]; i<sz(adj[cur]); i++) {
        int nxt = adj[cur][i];
        if ( match[nxt] == -1 || ( lv[match[nxt]] == lv[cur]+1 && dfs(match[nxt]) ) ) {
            match[cur] = nxt;
            match[nxt] = cur;
            return 1;
        }
    }
    return 0;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;

    for (int i=1; i<=n; i++) cin>>(A[i]+1);

    vector<bool> chk1(2*n*m);
    vector<bool> chk2(2*n*m);

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            if (A[i][j] != '*') continue;
            if (!chk1[i*m + j]) {
                int le = j;
                int ri;
                for (int k=j; k<=m; k++) {
                    if (A[i][k] != '*') break;
                    ri = k;
                    chk1[i*m + k] = 1;
                }
                ga.push_back(ti(i, le, ri));
            }

            if (!chk2[i*m + j]) {
                int lo = i;
                int hi;
                for (int k=i; k<=n; k++) {
                    if (A[k][j] != '*') break;
                    hi = k;
                    chk2[k*m + j] = 1;
                }
                se.push_back(ti(j, lo, hi));
            }
        }
    }

    sort(all(ga));
    sort(all(se));

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            if (A[i][j] != '*') continue;

            int st = lower_bound(all(ga), ti(i, j, inf)) - ga.begin() - 1;
            assert(~st);

            int en = lower_bound(all(se), ti(j, i, inf)) - se.begin() - 1;
            assert(~en);

            en += sz(ga);

            adj[st].push_back(en);
        }
    }

    memset(match, -1, sizeof(match));

    source.resize(sz(ga));
    iota(all(source), 0);

    int res = 0;

    while (bfs()) {
        memset(work, 0, sizeof(work));
        int ret = 0;
        for (auto i : source) {
            if (match[i] == -1 && dfs(i)) ++ret;
        }
        if (!ret) break;
        res += ret;
    }

    cout<<res<<'\n';

    return 0;
}
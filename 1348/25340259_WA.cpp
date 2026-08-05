#include<bits/stdc++.h>
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;
const int dx[] = {-1, 0, 1, 0};
const int dy[] = {0, -1, 0, 1};

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int sz;
char A[55][55];
int park[55][55];
vector<pi> cadj[105];
vector<pi> padj[105];
int mA[105], mB[105], lv[105], work[105], cost[105];
set<pi, greater<pi> > s;
bool visA[105], visB[105];
bool visited[105];

void bfs() {
    memset(lv, -1, sizeof lv);
    queue<int> q;
    for (int i=1; i<=sz; i++) {
        if (mA[i] != -1) continue;
        lv[i] = 0;
        q.push(i);
    }
    while (zmrl(q)) {
        int cur = q.front(); q.pop();
        for (auto &[nxt, _] : cadj[cur]) {
            if (mB[nxt] == -1 || lv[mB[nxt]] != -1) continue;
            lv[mB[nxt]] = lv[cur]+1;
            q.push(mB[nxt]);
        }
    }
}

bool dfs(int cur) {
    for (int &i=work[cur]; i<zmrl(cadj[cur]); i++) {
        auto &[nxt, d] = cadj[cur][i];
        if (mB[nxt] == -1) {
            s.insert(mp(cost[cur]=d, cur));
            mA[cur] = nxt;
            mB[nxt] = cur;
            return true;
        }
        if (lv[mB[nxt]] == lv[cur]+1 && dfs(mB[nxt])) {
            s.erase(mp(cost[mB[nxt]], mB[nxt]));
            s.insert(mp(cost[cur]=d, cur));
            mA[cur] = nxt;
            mB[nxt] = cur;
            return true;
        }
    }
    return false;
}

bool dfs2(int cur, int root) {
    visB[cur] = true;
    for (int &i=work[cur]; i<zmrl(padj[cur]); i++) {
        auto [nxt, d] = padj[cur][i];
        if (visA[nxt]) continue;
        if (d < s.begin()->fi) {
            if (nxt == root) {
                s.erase(mp(cost[nxt], nxt));
                s.insert(mp(cost[nxt]=d, nxt));
                mB[cur] = nxt;
                mA[nxt] = cur;
                visB[cur] = false;
                return true;
            }
            if (!visB[mA[nxt]]) {
                visA[nxt] = true;
                if (dfs2(mA[nxt], root)) {
                    s.erase(mp(cost[nxt], nxt));
                    s.insert(mp(cost[nxt]=d, nxt));
                    mB[cur] = nxt;
                    mA[nxt] = cur;
                    visA[nxt] = visB[cur] = false;
                    return true;
                }
                visA[nxt] = false;
            }
        }
    }
    return visB[cur] = false;
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n,m; cin>>n>>m;
    for (int i=1; i<=n; i++) cin>>(A[i]+1);
    vector<pi> car;
    car.pb(mp(0, 0));
    int pidx = 0;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            if (A[i][j]=='C') car.pb(mp(i, j));
            else if (A[i][j]=='P') park[i][j] = ++pidx;
        }
    }
    sz = zmrl(car)-1;
    if (sz==0) {
        cout<<0<<'\n';
        return 0;
    }
    if (pidx < sz) {
        cout<<-1<<'\n';
        return 0;
    }
    for (int i=1; i<=sz; i++) {
        queue<pi> q;
        q.push(car[i]);
        vector<vector<int> > lev(n+5, vector<int>(m+5, -1));
        lev[car[i].fi][car[i].se] = 0;
        while (zmrl(q)) {
            auto [x, y] = q.front(); q.pop();
            for (int k=0; k<4; k++) {
                if (!A[x+dx[k]][y+dy[k]] || A[x+dx[k]][y+dy[k]]=='X' || lev[x+dx[k]][y+dy[k]] != -1) continue;
                lev[x+dx[k]][y+dy[k]] = lev[x][y]+1;
                if (A[x+dx[k]][y+dy[k]] == 'P') {
                    cadj[i].pb(mp(park[x+dx[k]][y+dy[k]], lev[x+dx[k]][y+dy[k]]));
                    padj[park[x+dx[k]][y+dy[k]]].pb(mp(i, lev[x+dx[k]][y+dy[k]]));
                }
                q.push(mp(x+dx[k], y+dy[k]));
            }
        }
    }
    memset(mA, -1, sizeof mA);
    memset(mB, -1, sizeof mB);
    int cnt = 0;
    while (1) {
        bfs();
        int ret = 0;
        memset(work, 0, sizeof work);
        for (int i=1; i<=sz; i++) {
            if (mA[i] != -1) continue;
            if (dfs(i)) ret++;
        }
        if (!ret) break;
        cnt += ret;
    }
    if (cnt < sz) {
        cout<<-1<<'\n';
        return 0;
    }
    while (1) {
        memset(work, 0, sizeof work);
        auto it = s.begin();
        if (!dfs2(mA[it->se], it->se)) break;
    }
    cout<<s.begin()->fi<<'\n';
    return 0;
}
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

int ridx, cidx;
int mA[5050], mB[5050], lv[5050];
vector<int> adj[5050];

void bfs() {
    memset(lv, -1, sizeof(lv));
    queue<int> q;
    for (int i=1; i<=ridx; i++) {
        // A그룹에서는 매칭되지 않은 정점 찾기
        if (mA[i]) continue;
        lv[i] = 0;
        q.push(i);
    }
    while (zmrl(q)) {
        int cur = q.front(); q.pop();
        for (auto &nxt : adj[cur]) {
            // B그룹에서는 매칭된 정점 찾기, 큐에 A그룹 정점만 들어가도록
            if (!mB[nxt] || lv[mB[nxt]] != -1) continue;
            lv[mB[nxt]] = lv[cur] + 1;
            q.push(mB[nxt]);
        }
    }
}

bool dfs(int cur) {
    for (auto &nxt : adj[cur]) {
        // 매칭되지 않은 A->B 간선을 찾기
        if ( !mB[nxt] || ( lv[mB[nxt]] == lv[cur]+1 && dfs(mB[nxt]) ) ) {
            mA[cur] = nxt;
            mB[nxt] = cur;
            return true;
        }
    }
    return false;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    char A[105][105];
    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>(A[i]+1);
    pp Row[5050], Col[5050];
    for (int i=1; i<=n; i++) {
        int le=1;
        for (int j=1; j<=n; j++) {
            if (A[i][j]=='X') {
                if (j>le) {
                    Row[++ridx] = mp(i, mp(le, j-1));
                }
                le=j+1;
            }
        }
        if (A[i][n]=='.') {
            Row[++ridx] = mp(i, mp(le, n));
        }
    }
    for (int i=1; i<=n; i++) {
        int hi=1;
        for (int j=1; j<=n; j++) {
            if (A[j][i]=='X') {
                if (j>hi) {
                    Col[++cidx] = mp(i, mp(hi, j-1));
                }
                hi=j+1;
            }
        }
        if (A[n][i]=='.') {
            Col[++cidx] = mp(i, mp(hi, n));
        }
    }
    for (int i=1; i<=ridx; i++) {
        int row = Row[i].fi, le = Row[i].se.fi, ri = Row[i].se.se;
        for (int j=1; j<=cidx; j++) {
            int col = Col[j].fi, hi = Col[j].se.fi, lo = Col[j].se.se;
            if (le <= col && col <= ri && hi <= row && row <= lo) {
                adj[i].pb(j);
            }
        }
    }
    int res = 0;
    while (1) {
        bfs();
        int ret = 0;
        for (int i=1; i<=ridx; i++) {
            if (mA[i]) continue;
            if (dfs(i)) ret++;
        }
        if (!ret) break;
        res += ret;
    }
    cout<<res<<'\n';
    return 0;
}
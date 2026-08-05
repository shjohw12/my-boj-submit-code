#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
#include<bits/stdc++.h>
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int dx[] = {-1, -1, 0, 0, 1, 1};
const int dy[] = {-1, 1, -1, 1, -1, 1};

int oidx, eidx;
int mA[6410], mB[6410], lv[6410], work[6410];
vector<int> adj[6410];

void bfs() {
    memset(lv, -1, sizeof(int)*(oidx+5));
    queue<int> q;
    for (int i=1; i<=oidx; i++) {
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
    for (int &i=work[cur]; i<zmrl(adj[cur]); i++) {
        int nxt = adj[cur][i];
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
    int TC; cin>>TC;
    char A[85][85];
    int Idx[85][85];
    for (int tc=1; tc<=TC; tc++) {
        int n,m; cin>>n>>m;
        for (int i=1; i<=n; i++) cin>>(A[i]+1);
        oidx=0; eidx=0;
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=m; j++) {
                if (A[i][j] == '.') {
                    if (j&1) {
                        Idx[i][j] = ++oidx;
                    }
                    else {
                        Idx[i][j] = ++eidx;
                    }
                }
            }
        }
        for (int i=1; i<=oidx; i++) adj[i].clear();
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=m; j+=2) {
                if (A[i][j] != '.') continue;
                int st = Idx[i][j];
                for (int k=0; k<6; k++) {
                    if (i+dx[k]==0 || i+dx[k]==n+1 || j+dy[k]==0 || j+dy[k]==m+1 || A[i+dx[k]][j+dy[k]]!='.') continue;
                    adj[st].pb(Idx[i+dx[k]][j+dy[k]]);
                }
            }
        }
        memset(mA, 0, sizeof(int)*(oidx+5)); memset(mB, 0, sizeof(int)*(eidx+5));
        int res = 0;
        while (1) {
            bfs();
            int ret = 0;
            memset(work, 0, sizeof(int)*(oidx+5));
            for (int i=1; i<=oidx; i++) {
                if (mA[i]) continue;
                if (dfs(i)) ret++;
            }
            if (!ret) break;
            res += ret;
        }
        cout<<oidx+eidx-res<<'\n';
    }
    return 0;
}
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
using pp = pair<pii, int>;
const int dx[] = {-1, 0, 1, 0};
const int dy[] = {0, -1, 0, 1};

int sz,mid;
int mA[105], mB[105], lv[105];
vector<pii> adj[105];

void bfs() {
    memset(lv, -1, sizeof(lv));
    queue<int> q;
    for (int i=1; i<=sz; i++) {
        // A그룹에서는 매칭되지 않은 정점 찾기
        if (mA[i] != -1) continue;
        lv[i] = 0;
        q.push(i);
    }
    while (zmrl(q)) {
        int cur = q.front(); q.pop();
        for (auto &nxt : adj[cur]) {
            if (nxt.se > mid) continue;
            // B그룹에서는 매칭된 정점 찾기, 큐에 A그룹 정점만 들어가도록
            if (mB[nxt.fi] == -1 || lv[mB[nxt.fi]] != -1) continue;
            lv[mB[nxt.fi]] = lv[cur] + 1;
            q.push(mB[nxt.fi]);
        }
    }
}

bool dfs(int cur) {
    for (auto &nxt : adj[cur]) {
        if (nxt.se > mid) continue;
        // 매칭되지 않은 A->B 간선을 찾기
        if ( mB[nxt.fi] == -1 || ( lv[mB[nxt.fi]] == lv[cur]+1 && dfs(mB[nxt.fi]) ) ) {
            mA[cur] = nxt.fi;
            mB[nxt.fi] = cur;
            return true;
        }
    }
    return false;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    char A[55][55];
    memset(A, 'X', sizeof(A));
    for (int i=1; i<=n; i++) cin>>(A[i]+1);
    for (int i=1; i<=n; i++) {
        A[i][m+1] = 'X';
    }
    vector<pii> car;
    car.pb(mp(0,0));
    int pidx = 0;
    int park[55][55];
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            if (A[i][j]=='C') car.pb(mp(i,j));
            else if (A[i][j]=='P') park[i][j] = ++pidx;
        }
    }
    sz = zmrl(car) - 1;
    if (!sz) {
        cout<<0<<'\n';
        return 0;
    }
    if (pidx < sz) {
        cout<<-1<<'\n';
        return 0;
    }
    int le=1<<30, ri=0;
    for (int i=1; i<=sz; i++) {
        queue<pp> q;
        q.push(mp(car[i], 0));
        vector<vector<bool> > visited(n+5, vector<bool>(m+5, false));
        visited[car[i].fi][car[i].se] = true;
        while (zmrl(q)) {
            int lv = q.front().se;
            pii cur = q.front().fi; q.pop();
            int ro = cur.fi, co = cur.se;
            for (int k=0; k<4; k++) {
                if (A[ro+dx[k]][co+dy[k]] == 'X' || visited[ro+dx[k]][co+dy[k]]) continue;
                visited[ro+dx[k]][co+dy[k]] = true;
                if (A[ro+dx[k]][co+dy[k]] == 'P') {
                    adj[i].pb(mp(park[ro+dx[k]][co+dy[k]], lv+1));
                    le = min(le, lv+1);
                    ri = max(ri, lv+1);
                }
                q.push(mp(mp(ro+dx[k], co+dy[k]), lv+1));
            }
        }
    }
    int res=1<<30;
    while (le<=ri) {
        mid=le+ri>>1;
        int cnt=0;
        memset(mA, -1, sizeof(mA));
        memset(mB, -1, sizeof(mB));
        while (1) {
            bfs();
            int ret = 0;
            for (int i=1; i<=sz; i++) {
                if (mA[i] != -1) continue;
                if (dfs(i)) ret++;
            }
            if (!ret) break;
            cnt+=ret;
        }
        if (cnt==sz) {
            res=mid;
            ri=mid-1;
        }
        else le=mid+1;
    }
    cout<<(res==1<<30 ? -1 : res)<<'\n';
    return 0;
}
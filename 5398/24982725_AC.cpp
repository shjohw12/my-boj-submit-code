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
using pp = pair<pii, string>;

int n;
int mA[505], mB[505], lv[505];
vector<int> adj[505];

void bfs() {
    memset(lv, -1, sizeof(lv));
    queue<int> q;
    for (int i=1; i<=n; i++) {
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
    int TC; cin>>TC;
    pp H[505], V[505];
    for (int tc=1; tc<=TC; tc++) {
        int h,v; cin>>h>>v;
        for (int i=1; i<=h; i++) {
            adj[i].clear();
            cin>>H[i].fi.fi>>H[i].fi.se>>H[i].se;
        }
        for (int i=1; i<=v; i++) {
            cin>>V[i].fi.fi>>V[i].fi.se>>V[i].se;
        }
        for (int i=1; i<=h; i++) {
            int x = H[i].fi.fi, y = H[i].fi.se, l = zmrl(H[i].se);
            for (int j=1; j<=v; j++) {
                int xx = V[j].fi.fi, yy = V[j].fi.se, ll = zmrl(V[j].se);
                if (x <= xx && xx <= x+l-1 && yy <= y && y <= yy+ll-1 && H[i].se[xx-x] != V[j].se[y-yy]) {
                    adj[i].pb(j);
                }
            }
        }
        n=h;
        int res = 0;
        memset(mA, 0, sizeof(mA));
        memset(mB, 0, sizeof(mB));
        while (1) {
            bfs();
            int ret = 0;
            for (int i=1; i<=n; i++) {
                if (mA[i]) continue;
                if (dfs(i)) ret++;
            }
            if (!ret) break;
            res += ret;
        }
        cout<<h+v-res<<'\n';
    }
    return 0;
}
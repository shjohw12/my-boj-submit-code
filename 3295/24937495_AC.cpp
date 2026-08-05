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

int n;
int mA[1010], mB[1010], lv[1010];
vector<int> adj[1010];

void bfs() {
    memset(lv, -1, sizeof(int)*(n+5));
    queue<int> q;
    for (int i=0; i<n; i++) {
        // A그룹에서는 매칭되지 않은 정점 찾기
        if (mA[i] != -1) continue;
        lv[i] = 0;
        q.push(i);
    }
    while (zmrl(q)) {
        int cur = q.front(); q.pop();
        for (auto &nxt : adj[cur]) {
            // B그룹에서는 매칭된 정점 찾기, 큐에 A그룹 정점만 들어가도록
            if (mB[nxt] == -1 || lv[mB[nxt]] != -1) continue;
            lv[mB[nxt]] = lv[cur] + 1;
            q.push(mB[nxt]);
        }
    }
}

bool dfs(int cur) {
    for (auto &nxt : adj[cur]) {
        // 매칭되지 않은 A->B 간선을 찾기
        if ( mB[nxt] == -1 || ( lv[mB[nxt]] == lv[cur]+1 && dfs(mB[nxt]) ) ) {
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
    for (int tc=1; tc<=TC; tc++) {
        int m; cin>>n>>m;
        for (int i=0; i<n; i++) adj[i].clear();
        memset(mA, -1, sizeof(int)*(n+5));
        memset(mB, -1, sizeof(int)*(n+5));
        while (m--) {
            int a,b; cin>>a>>b;
            adj[a].pb(b);
        }
        int res = 0;
        while (1) {
            bfs();
            int ret = 0;
            for (int i=0; i<n; i++) {
                if (mA[i] != -1) continue;
                if (dfs(i)) ret++;
            }
            if (!ret) break;
            res += ret;
        }
        cout<<res<<'\n';
    }
    return 0;
}
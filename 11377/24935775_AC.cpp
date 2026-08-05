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

int sz;
int mA[2020], mB[2020], lv[2020];
vector<int> adj[2020];

void bfs() {
    memset(lv, -1, sizeof(lv));
    queue<int> q;
    for (int i=1; i<=sz; i++) {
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
    int n,m,k; cin>>n>>m>>k;
    for (int i=1; i<=n; i++) {
        int cnt; cin>>cnt;
        while (cnt--) {
            int a; cin>>a;
            adj[i].pb(a);
            adj[i+n].pb(a);
        }
    }
    int res = 0;
    sz = n;
    while (1) {
        bfs();
        int ret = 0;
        for (int i=1; i<=sz; i++) {
            if (mA[i]) continue;
            if (dfs(i)) ret++;
        }
        if (!ret) break;
        res += ret;
    }
    int res2 = 0;
    sz = 2*n;
    while (1) {
        bfs();
        int ret = 0;
        for (int i=1; i<=sz; i++) {
            if (mA[i]) continue;
            if (dfs(i)) ret++;
        }
        if (!ret) break;
        res2 += ret;
    }
    res2 = min(res2, k);
    cout<<res+res2<<'\n';
    return 0;
}
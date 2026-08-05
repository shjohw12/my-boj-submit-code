#include<bits/stdc++.h>
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

int n,mid;
int mA[200200], mB[400400], lv[200200], work[200200];
vector<pii> adj[200200];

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
            if (nxt.se > mid || !mB[nxt.fi] || lv[mB[nxt.fi]] != -1) continue;
            lv[mB[nxt.fi]] = lv[cur] + 1;
            q.push(mB[nxt.fi]);
        }
    }
}

bool dfs(int cur) {
    for (int &i=work[cur]; i<zmrl(adj[cur]); i++) {
        if (adj[cur][i].se > mid) continue;
        int nxt = adj[cur][i].fi;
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
    cin>>n;
    for (int i=1; i<=n; i++) {
        int a,b; cin>>a>>b;
        adj[i].pb(mp(a,b));
        cin>>a>>b;
        adj[i].pb(mp(a,b));
    }
    int le=0, ri=1000000, res=1000001;
    while (le<=ri) {
        mid=le+ri>>1;
        int cnt = 0;
        memset(mA, 0, sizeof(mA));
        memset(mB, 0, sizeof(mB));
        while (1) {
            bfs();
            int ret = 0;
            memset(work, 0, sizeof(work));
            for (int i=1; i<=n; i++) {
                if (mA[i]) continue;
                if (dfs(i)) ret++;
            }
            if (!ret) break;
            cnt += ret;
        }
        if (cnt==n) {
            res=mid;
            ri=mid-1;
        }
        else le=mid+1;
    }
    if (res==1000001) res=-1;
    cout<<res<<'\n';
    return 0;
}
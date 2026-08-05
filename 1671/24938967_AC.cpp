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
int mA[105], mB[105], lv[105];
vector<int> adj[105];

void bfs() {
    memset(lv, -1, sizeof(lv));
    queue<int> q;
    for (int i=1; i<=2*n; i++) {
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
    cin>>n;
    int A[55][3];
    for (int i=1; i<=n; i++) cin>>A[i][0]>>A[i][1]>>A[i][2];
    for (int i=1; i<n; i++) {
        for (int j=i+1; j<=n; j++) {
            if (A[i][0] >= A[j][0] && A[i][1] >= A[j][1] && A[i][2] >= A[j][2]) {
                adj[i].pb(j);
                adj[n+i].pb(j);
            }
            else if (A[j][0] >= A[i][0] && A[j][1] >= A[i][1] && A[j][2] >= A[i][2]) {
                adj[j].pb(i);
                adj[n+j].pb(i);
            }
        }
    }
    int res = 0;
    while (1) {
        bfs();
        int ret = 0;
        for (int i=1; i<=2*n; i++) {
            if (mA[i]) continue;
            if (dfs(i)) ret++;
        }
        if (!ret) break;
        res += ret;
    }
    cout<<n-res<<'\n';
    return 0;
}
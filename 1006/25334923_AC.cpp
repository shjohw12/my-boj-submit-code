#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int xx,yy;
int n,x,y;
int mA[10010], mB[10010], lv[10010], work[10010];
vector<int> adj[10010];

void bfs() {
    memset(lv, -1, sizeof(int)*(n+5));
    queue<int> q;
    for (int i=1; i<=n; i++) {
        if (xx) {
            if (i==xx || i==yy) continue;
        }
        // A그룹에서는 매칭되지 않은 정점 찾기
        if (mA[i]) continue;
        lv[i] = 0;
        q.push(i);
    }
    while (zmrl(q)) {
        int cur = q.front(); q.pop();
        for (auto &nxt : adj[cur]) {
            if (x) {
                if (nxt==x || nxt==y) continue;
            }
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
        if (x) {
            if (nxt==x || nxt==y) continue;
        }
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
    int A[20020];
    for (int tc=1; tc<=TC; tc++) {
        int w; cin>>n>>w;
        bool odd = n&1 ? 1 : 0;
        if (odd) ++n;
        for (int i=1; i<=n-odd; i++) cin>>A[i];
        if (odd) A[n] = inf;
        for (int i=n+1; i<=2*n-odd; i++) cin>>A[i];
        if (odd) A[2*n] = inf;
        if (n==2 && odd) {
            cout<<(A[1]+A[3]<=w ? 1 : 2)<<'\n';
            continue;
        }
        for (int i=1; i<=n; i++) adj[i].clear();
        for (int i=1; i<=n/2; i++) {
            int cur = 2*i-1;
            if (A[cur] + A[cur-1==0 ? n : cur-1] <= w) {
                adj[i].pb(i-1==0 ? n/2 : i-1);
            }
            if (A[cur] + A[cur+1] <= w) {
                adj[i].pb(i);
            }
            if (A[cur] + A[cur+n] <= w) {
                adj[i].pb(i+n/2);
            }
        }
        for (int i=n/2+1; i<=n; i++) {
            int cur = 2*i;
            if (A[cur] + A[cur-1] <= w) {
                adj[i].pb(i);
            }
            if (A[cur] + A[cur+1==2*n+1 ? n+1 : cur+1] <= w) {
                adj[i].pb(i+1==n+1 ? n+1-n/2 : i+1);
            }
            if (A[cur] + A[cur-n] <= w) {
                adj[i].pb(i-n/2);
            }
        }
        memset(mA, 0, sizeof(int)*(n+5));
        memset(mB, 0, sizeof(int)*(n+5));
        int res = 2*(n-odd);
        x=0; y=0; xx=0; yy=0;
        while (1) {
            bfs();
            int ret = 0;
            memset(work, 0, sizeof(int)*(n+5));
            for (int i=1; i<=n; i++) {
                if (mA[i]) continue;
                if (dfs(i)) ret++;
            }
            if (!ret) break;
            res -= ret;
        }
        if (odd) {
            if (A[1] + A[n-1] <= w) {
                int tmp = 2*n-3;
                memset(mA, 0, sizeof(int)*(n+5));
                memset(mB, 0, sizeof(int)*(n+5));
                xx=1; yy=n/2;
                x=0; y=0;
                while (1) {
                    bfs();
                    int ret = 0;
                    memset(work, 0, sizeof(int)*(n+5));
                    for (int i=1; i<=n; i++) {
                        if (xx) {
                            if (i==xx || i==yy) continue;
                        }
                        if (mA[i]) continue;
                        if (dfs(i)) ret++;
                    }
                    if (!ret) break;
                    tmp -= ret;
                }
                res = min(res, tmp);
            }
            if (A[n+1] + A[2*n-1] <= w) {
                int tmp = 2*n-3;
                memset(mA, 0, sizeof(int)*(n+5));
                memset(mB, 0, sizeof(int)*(n+5));
                xx=0; yy=0;
                x=n/2+1; y=n;
                while (1) {
                    bfs();
                    int ret = 0;
                    memset(work, 0, sizeof(int)*(n+5));
                    for (int i=1; i<=n; i++) {
                        if (mA[i]) continue;
                        if (dfs(i)) ret++;
                    }
                    if (!ret) break;
                    tmp -= ret;
                }
                res = min(res, tmp);
            }
            if (A[1] + A[n-1] <= w && A[n+1] + A[2*n-1] <=w) {
                int tmp = 2*n-4;
                memset(mA, 0, sizeof(int)*(n+5));
                memset(mB, 0, sizeof(int)*(n+5));
                xx=1; yy=n/2;
                x=n/2+1; y=n;
                while (1) {
                    bfs();
                    int ret = 0;
                    memset(work, 0, sizeof(int)*(n+5));
                    for (int i=1; i<=n; i++) {
                        if (xx) {
                            if (i==xx || i==yy) continue;
                        }
                        if (mA[i]) continue;
                        if (dfs(i)) ret++;
                    }
                    if (!ret) break;
                    tmp -= ret;
                }
                res = min(res, tmp);
            }
        }
        cout<<res<<'\n';
    }
    return 0;
}
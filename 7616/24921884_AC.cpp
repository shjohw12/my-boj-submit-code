#include<bits/stdc++.h>
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

int n;
int lv[10010], work[10010];
bitset<10010> cap[10010];
bitset<10010> adj[10010];

bool bfs() {
    memset(lv, -1, sizeof(int)*(2*n+5));
    queue<int> q;
    lv[3] = 0; q.push(3);
    while (zmrl(q)) {
        int cur = q.front(); q.pop();
        for (int i=2; i<=2*n+1; i++) {
            if (lv[i] != -1 || !cap[cur][i]) continue;
            lv[i] = lv[cur]+1;
            q.push(i);
        }
    }
    return lv[4] != -1;
}

int dfs(int cur) {
    if (cur == 4) return 1;
    for (int &i=work[cur]; i<=2*n+1; i++) {
        if (lv[i] != lv[cur]+1 || !cap[cur][i]) continue;
        int ret = dfs(i);
        if (ret > 0) {
            cap[cur][i] = false;
            cap[i][cur] = true;
            return ret;
        }
    }
    return 0;
}

void dfs2(int cur, vector<int> &v) {
    if (cur & 1) v.pb(cur>>1);
    if (cur == 4) {
        for (auto &a : v) {
            cout<<a<<' ';
        }
        cout<<"2\n";
        return;
    }
    for (int i=2; i<=2*n+1; i++) {
        if (!cap[cur][i] && adj[cur][i]) dfs2(i, v);
    }
    if (cur & 1) v.pop_back();
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    for (int tc=1;; tc++) {
        int k; cin>>k>>n;
        if (!k) break;
        cout<<"Case "<<tc<<":\n";
        for (int i=2; i<=2*n+1; i++) {
            cap[i].reset();
            adj[i].reset();
        }
        for (int i=1; i<=n; i++) {
            int st = i<<1;
            if (i>2) {
                cap[st][st^1] = true;
                adj[st][st^1] = true;
            }
            vector<bool> flag(n+5, false);
            while (1) {
                int en; cin>>en;
                if (!flag[en]) {
                    flag[en] = true;
                    en<<=1;
                    cap[st^1][en] = true;
                    adj[st^1][en] = true;
                }
                if (cin.get() == '\n') break;
            }
        }
        int cnt = 0;
        while (bfs()) {
            memset(work, 0, sizeof(int)*(2*n+5));
            while (1) {
                int ret = dfs(3);
                if (!ret) break;
                cnt+=ret;
                if (cnt == k) break;
            }
            if (cnt == k) break;
        }
        if (cnt < k) {
            cout<<"Impossible\n\n";
            continue;
        }
        vector<int> v;
        dfs2(3, v);
        cout<<'\n';
    }
    return 0;
}
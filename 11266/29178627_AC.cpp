#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

const int N = 10010;
const int M = 100100;

vector<int> adj[N];

int in[N], low[N];
int num;

pi edge[M];
int top = -1;

vector<pi> bcc[N];
int bcc_num;

vector<pi> bridge;
vector<int> cut;

void dfs(int cur, int p=-1) {
    int chd = 0;
    bool flag = 0;
    low[cur] = in[cur] = ++num;

    for (auto &nxt : adj[cur]) {
        if (nxt == p || in[cur] < in[nxt]) continue;

        edge[++top] = pi(cur, nxt);

        // tree edge
        if (!in[nxt]) {
            ++chd;
            dfs(nxt, cur);
            low[cur] = min(low[cur], low[nxt]);

            // bcc
            if (in[cur] <= low[nxt]) {
                flag = 1;
                ++bcc_num;
                while (edge[top] != pi(cur, nxt)) {
                    bcc[bcc_num].push_back(edge[top--]);
                }
                bcc[bcc_num].push_back(edge[top--]);
                // bridge
                if (in[cur] < low[nxt]) {
                    bridge.push_back(pi(cur,nxt));
                }
            }
        }
        // back edge
        else {
            low[cur] = min(low[cur], in[nxt]);
        }
    }

    // cut
    if (p == -1) {
        if (chd >= 2) cut.push_back(cur);
    }
    else {
        if (flag) cut.push_back(cur);
    }

}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;
    while (m--) {
        int a,b; cin>>a>>b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    for (int i=1; i<=n; i++) {
        if (!in[i]) dfs(i);
    }

    sort(all(cut));
    cout<<sz(cut)<<'\n';
    for (auto &i : cut) cout<<i<<' ';
    cout<<'\n';

    return 0;
}
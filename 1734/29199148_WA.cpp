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

const int N = 100100, M = 500500;

// bct node
struct node {
    bool cut;
    bool bridge;
    vector<int> adj;
};

vector<pi> adj[N];
pi edge[M];

int in[N], low[N];
int num;

int st[M];
int top = -1;

node bct[N<<1];
int bct_num;

// vtx2bct[i] : 정점 i의 bct 노드 번호
int vtx2bct[N];
// edge2bct[i] : 간선 i의 bct 노드 번호
int edge2bct[M];

vector<int> cut;

void dfs(int cur, int p=-1) {
    int chd = 0;
    bool flag = 0;
    low[cur] = in[cur] = ++num;

    for (auto &[nxt,edgeidx] : adj[cur]) {
        if (nxt == p || in[cur] < in[nxt]) continue;

        st[++top] = edgeidx;

        // tree edge
        if (!in[nxt]) {
            ++chd;
            dfs(nxt, cur);
            low[cur] = min(low[cur], low[nxt]);

            // bcc
            if (in[cur] <= low[nxt]) {
                flag = 1;
                ++bct_num;
                while (st[top] != edgeidx) {
                    edge2bct[st[top]] = bct_num;

                    int x = edge[st[top]].x;
                    int y = edge[st[top]].y;

                    vtx2bct[x] = vtx2bct[y] = bct_num;

                    --top;
                }
                edge2bct[st[top]] = bct_num;
                int x = edge[st[top]].x;
                int y = edge[st[top]].y;

                vtx2bct[x] = vtx2bct[y] = bct_num;
                --top;

                // bridge
                if (in[cur] < low[nxt]) {
                    bct[bct_num].bridge = 1;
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
        if (chd >= 2) {
            cut.push_back(cur);
        }
    }
    else {
        if (flag) {
            cut.push_back(cur);
        }
    }
}

int lv[N<<1];
int par[20][N<<1];

void make_tree(int cur) {
    for (auto &nxt : bct[cur].adj) {
        if (nxt == par[0][cur] || lv[nxt]) continue;
        par[0][nxt] = cur;
        lv[nxt] = lv[cur] + 1;
        make_tree(nxt);
    }
}

int lca(int a, int b) {
    if (lv[a] < lv[b]) swap(a,b);
    for (int d=lv[a]-lv[b]; d; d^=d&-d) {
        a = par[__builtin_ctz(d)][a];
    }
    if (a == b) return a;

    for (int i=__lg(lv[a]); ~i; i--) {
        if (par[i][a] != par[i][b]) {
            a = par[i][a];
            b = par[i][b];
        }
    }

    return par[0][a];
}

int zip2idx[M];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;

    vector<pi> zip(m);

    for (int i=1; i<=m; i++) {
        int a,b; cin>>a>>b;
        if (a>b) swap(a,b);
        adj[a].push_back(pi(b,i));
        adj[b].push_back(pi(a,i));
        edge[i] = pi(a,b);
        zip[i-1] = edge[i];
    }

    sort(all(zip));

    for (int i=1; i<=m; i++) {
        int x = lower_bound(all(zip), edge[i]) - zip.begin();
        zip2idx[x] = i;
    }

    dfs(1);


    for (auto &i : cut) {
        int st = ++bct_num;
        bct[bct_num].cut = 1;
        vtx2bct[i] = bct_num;
        for (auto &[nxt,edgeidx] : adj[i]) {
            int en = edge2bct[edgeidx];
            bct[st].adj.push_back(en);
            bct[en].adj.push_back(st);
        }
    }

    make_tree(1);

    for (int i=1; i<=19; i++) {
        for (int j=1; j<=n; j++) {
            par[i][j] = par[i-1][par[i-1][j]];
        }
    }


    int q; cin>>q;
    while (q--) {
        int type; cin>>type;
        if (type == 2) {
            int a,b,c; cin>>a>>b>>c;
            int A = vtx2bct[a];
            int B = vtx2bct[b];
            int C = vtx2bct[c];
            if (bct[C].cut == 0) {
                cout<<"yes"<<'\n';
                continue;
            }
            if (lv[B] > lv[A]) swap(A,B);

            int ab = lca(A,B);
            int ac = lca(A,C);
            int bc = lca(B,C);

            if (ab == B) {
                if (ac == C && bc == B) cout<<"no"<<'\n';
                else cout<<"yes"<<'\n';
                continue;
            }

            if (ac == A) {
                cout<<"yes"<<'\n';
                continue;
            }
            if (bc == B) {
                cout<<"yes"<<'\n';
                continue;
            }

            if (ac != ab && bc != ab) {
                cout<<"yes"<<'\n';
            }
            else {
                cout<<"no"<<'\n';
            }
        }
        else {
            int a,b,g1,g2; cin>>a>>b>>g1>>g2;
            if (g1>g2) swap(g1,g2);
            int x = lower_bound(all(zip), pi(g1,g2)) - zip.begin();
            int edgeidx = zip2idx[x];

            int C = edge2bct[edgeidx];
            if (bct[C].bridge == 0) {
                cout<<"yes"<<'\n';
                continue;
            }


            int A = vtx2bct[a];
            int B = vtx2bct[b];
            if (lv[B] > lv[A]) swap(A,B);

            int ab = lca(A,B);
            int ac = lca(A,C);
            int bc = lca(B,C);

            if (ab == B) {
                if (ac == C && bc == B) cout<<"no"<<'\n';
                else cout<<"yes"<<'\n';
                continue;
            }

            if (ac == A) {
                cout<<"yes"<<'\n';
                continue;
            }
            if (bc == B) {
                cout<<"yes"<<'\n';
                continue;
            }

            if (ac != ab && bc != ab) {
                cout<<"yes"<<'\n';
            }
            else {
                cout<<"no"<<'\n';
            }
        }
    }

    return 0;
}
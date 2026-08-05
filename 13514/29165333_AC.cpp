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

template<typename T,typename O=less<T>>
struct heap_set {
    priority_queue<T,vector<T>,O> pq,del;

    const T& top() const {
        return pq.top();
    }
    int size() const {
        return sz(pq) - sz(del);
    }
    void flush() {
        while (sz(del) && pq.top() == del.top()) {
            pq.pop(); del.pop();
        }
    }
    void push(const T x) {
        pq.push(x); flush();
    }
    void pop() {
        pq.pop(); flush();
    }
    void erase(const T x) {
        del.push(x); flush();
    }
};

const int N = 100100;

vector<int> adj[N];
int par[N], lv[N];

pi table[20][N<<1];
int in[N<<1];
int out[N<<1];
int num;


void dfs(int cur) {
    table[0][++num] = pi(lv[cur], cur);
    in[cur] = num;

    for (auto &nxt : adj[cur]) {
        if (nxt == par[cur]) continue;
        par[nxt] = cur;
        lv[nxt] = lv[cur] + 1;
        dfs(nxt);
    }

    table[0][++num] = pi(lv[cur], cur);
    out[cur] = num;
}

int lca(int a, int b) {
    if (in[a] > in[b]) swap(a,b);

    if (out[a] >= out[b]) return a;

    a = out[a], b = in[b];

    int lg = __lg(b-a);

    int ret = par[min(table[lg][a], table[lg][b-(1<<lg)+1]).y];
    if (ret == 0) ret = 1;

    return ret;
}

int dist(int a, int b) {
    int top = lca(a,b);
    return lv[a] + lv[b] - lv[top]*2;
}

int sub[N];
int cap;

bool vis[N];

int cent_par[N];

heap_set<int,greater<int>> se[N];

void getsub(int cur, int p=-1) {
    sub[cur] = 1;
    for (auto &nxt : adj[cur]) {
        if (nxt == p || vis[nxt]) continue;
        getsub(nxt, cur);
        sub[cur] += sub[nxt];
    }
}

int getcent(int cur, int p=-1) {
    for (auto &nxt : adj[cur]) {
        if (nxt == p || vis[nxt]) continue;
        if (sub[nxt]*2 > cap) return getcent(nxt, cur);
    }
    return cur;
}

void make_tree(int cur, int p=-1) {

    getsub(cur);
    cap = sub[cur];
    int cent = getcent(cur);

    cent_par[cent] = p;
    vis[cent] = 1;

    for (auto &nxt : adj[cent]) {
        if (vis[nxt]) continue;
        make_tree(nxt, cent);
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<n; i++) {
        int a,b; cin>>a>>b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1);

    for (int i=1; i<20; i++) {
        for (int j=1; j+(1<<i-1)<=num; j++) {
            table[i][j] = min(table[i-1][j], table[i-1][j+(1<<i-1)]);
        }
    }

    make_tree(1);

    int q; cin>>q;
    vector<bool> chk(n+5, 0);
    while (q--) {
        int type,x; cin>>type>>x;
        if (type == 1) {
            if (chk[x]) {
                for (int i=x; ~i; i=cent_par[i]) {
                    se[i].erase(dist(i, x));
                }
            }
            else {
                for (int i=x; ~i; i=cent_par[i]) {
                    se[i].push(dist(i, x));
                }
            }
            chk[x] = !chk[x];
        }
        else {
            int res = inf;
            for (int i=x; ~i; i=cent_par[i]) {
                if (sz(se[i])) {
                    res = min(res, dist(i,x) + se[i].top());
                }
            }
            if (res == inf) res = -1;
            cout<<res<<'\n';
        }
    }


    return 0;
}
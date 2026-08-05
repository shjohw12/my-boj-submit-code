#pragma GCC optimize("O3")
#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include <bits/stdc++.h>
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int inf = 1e6;

struct tp {
    int x,y,z,w;
};

vector<int> adj[400400], rev[400400];
vector<int> post;
bool visited[400400];
int sccinv[400400];
int cnt;

int getidx(pii x, vector<pii> &v) {
    return lower_bound(ahen(v), x) - v.begin();
}

void dfs(int cur, vector<int> &post) {
    visited[cur] = true;
    for (auto &nxt : rev[cur]) {
        if (!visited[nxt]) dfs(nxt, post);
    }
    post.pb(cur);
}

void dfs2(int cur) {
    visited[cur] = false;
    sccinv[cur] = cnt;
    for (auto &nxt : adj[cur]) {
        if (visited[nxt]) dfs2(nxt);
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int le=0,ri=0,res=-1;
    tp A[200200];
    vector<pii> node;
    for (int i=1; i<=n; i++) {
        cin>>A[i].x>>A[i].y>>A[i].z>>A[i].w;
        ri=max(ri,max(A[i].y, A[i].w));
        node.pb({A[i].x, i});
        node.pb({A[i].z, i});
    }
    sort(ahen(node));
    int sz = zmrl(node);
    vector<pii> frd;
    for (int i=1; i<=n; i++) {
        int a = A[i].x, ak = A[i].y, b = A[i].z, bk = A[i].w;
        int n1 = getidx({a, i}, node), n2 = getidx({b, i}, node);
        adj[n1<<1|1].pb(n2<<1); rev[n2<<1].pb(n1<<1|1);
        adj[n2<<1|1].pb(n1<<1); rev[n1<<1].pb(n2<<1|1);
        frd.pb({n1, ak}); frd.pb({n2, bk});
    }
    for (int i=0; i<sz-1; i++) {
        if (node[i].fi != node[i+1].fi) continue;
        adj[i<<1].pb((i+1)<<1|1); rev[(i+1)<<1|1].pb(i<<1);
        adj[(i+1)<<1].pb(i<<1|1); rev[i<<1|1].pb((i+1)<<1);
        i++;
    }
    while (le<=ri) {
        int mid = (le+ri)/2;
        memset(visited, false, sizeof(sz<<1));
        cnt = 0;
        vector<int> post;
        for (auto &cur : frd) {
            if (cur.se > mid) {
                int n1 = cur.fi;
                adj[n1<<1].pb(n1<<1|1); rev[n1<<1|1].pb(n1<<1);
            }
        }
        for (int i=0; i<(sz<<1); i++) {
            if (!visited[i]) dfs(i, post);
        }
        auto it = post.rbegin();
        for (; it!=post.rend(); ++it) {
            if (visited[*it]) {
                cnt++;
                dfs2(*it);
            }
        }
        bool flag = true;
        for (int i=0; i<sz; i++) {
            if (sccinv[i<<1] == sccinv[i<<1|1]) {
                flag = false;
                break;
            }
        }
        if (flag) {
            res = mid;
            ri = mid-1;
        }
        else le = mid+1;
        for (auto &cur : frd) {
            if (cur.se > mid) {
                int n1 = cur.fi;
                adj[n1<<1].pop_back(); rev[n1<<1|1].pop_back();
            }
        }
    }
    cout << res << '\n';
    return 0;
}
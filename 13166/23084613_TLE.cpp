#include <bits/stdc++.h>
#define int long long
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

void dfs(int cur) {
    visited[cur] = true;
    for (auto &nxt : rev[cur]) {
        if (!visited[nxt]) dfs(nxt);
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
    tp A[200200];
    vector<pii> node;
    for (int i=1; i<=n; i++) {
        int x,y,z,w; cin>>x>>y>>z>>w;
        A[i] = {x,y,z,w};
        node.pb({x, i});
        node.pb({z, i});
    }
    sort(ahen(node));
    int sz = zmrl(node);
    for (int i=1; i<=n; i++) {
        int a = A[i].x, b = A[i].z;
        int n1 = getidx({a, i}, node), n2 = getidx({b, i}, node);
        adj[n1<<1|1].pb(n2<<1); rev[n2<<1].pb(n1<<1|1);
        adj[n2<<1|1].pb(n1<<1); rev[n1<<1].pb(n2<<1|1);
    }
    for (int i=0; i<sz-1; i++) {
        if (node[i].fi != node[i+1].fi) continue;
        adj[i<<1].pb((i+1)<<1|1); rev[(i+1)<<1|1].pb(i<<1);
        adj[(i+1)<<1].pb(i<<1|1); rev[i<<1|1].pb((i+1)<<1);
        i++;
    }
    int le = 0, ri = inf, res = -1;
    while (le<=ri) {
        int mid = (le+ri)/2;
        memset(visited, false, sizeof(sz<<1));
        cnt = 0;
        post.clear();
        for (int i=1; i<=n; i++) {
            int a = A[i].x, ak = A[i].y, b = A[i].z, bk = A[i].w;
            int n1 = getidx({a, i}, node), n2 = getidx({b, i}, node);
            if (ak > mid) {
                adj[n1<<1].pb(n1<<1|1); rev[n1<<1|1].pb(n1<<1);
            }
            if (bk > mid) {
                adj[n2<<1].pb(n2<<1|1); rev[n2<<1|1].pb(n2<<1);
            }
        }
        for (int i=0; i<(sz<<1); i++) {
            if (!visited[i]) dfs(i);
        }
        reverse(ahen(post));
        for (auto &cur : post) {
            if (visited[cur]) {
                cnt++;
                dfs2(cur);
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
        for (int i=1; i<=n; i++) {
            int a = A[i].x, ak = A[i].y, b = A[i].z, bk = A[i].w;
            int n1 = getidx({a, i}, node), n2 = getidx({b, i}, node);
            if (ak > mid) {
                adj[n1<<1].pop_back(); rev[n1<<1|1].pop_back();
            }
            if (bk > mid) {
                adj[n2<<1].pop_back(); rev[n2<<1|1].pop_back();
            }
        }
    }
    cout << res << '\n';
    return 0;
}
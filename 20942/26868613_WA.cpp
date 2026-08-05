#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

vector<int> adj[500500];
vector<int> rev[500500];
vector<bool> visited(500500);
vector<int> post;
vector<int> scc[500500];
int sccnum[500500];
int num;

void addedge(int st, int en) {
    adj[st].pb(en);
    rev[en].pb(st);
}

void dfs(int cur) {
    visited[cur] = true;
    for (auto &nxt : rev[cur]) {
        if (!visited[nxt]) dfs(nxt);
    }
    post.pb(cur);
}

void dfs2(int cur) {
    scc[num].pb(cur);
    sccnum[cur] = num;
    visited[cur] = false;
    for (auto &nxt : adj[cur]) {
        if (visited[nxt]) dfs2(nxt);
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    for (int i=0; i<n; i++) {
        int a; cin>>a;
        if (a) {
            for (int j=0; j<5; j++) {
                int v = i*5 + j;
                int r = a%2;
                if (r) {
                    addedge(v<<1, v<<1|1);
                }
                else {
                    addedge(v<<1|1, v<<1);
                }
                a/=2;
            }
        }
        else {
            a = i*5 + 4;
            int b = i*5 + 3;
            int c = i*5 + 2;
            addedge(a<<1|1, b<<1);
            addedge(b<<1|1, a<<1);
            addedge(a<<1|1, c<<1);
            addedge(c<<1|1, a<<1);
            addedge(a<<1, b<<1|1);
            addedge(b<<1, a<<1|1);
        }
    }
    int m; cin>>m;
    while (m--) {
        char type; int a,b,c; cin>>type>>a>>b>>c;
        --a; --b;
        if (type == '&') {
            for (int j=0; j<5; j++) {
                int aa = a*5 + j;
                int bb = b*5 + j;
                int r = c%2;
                // 둘 다 1
                if (r) {
                    addedge(aa<<1, aa<<1|1);
                    addedge(bb<<1, bb<<1|1);
                }
                // 둘 중 하나라도 0
                else {
                    addedge(aa<<1|1, bb<<1);
                    addedge(bb<<1|1, aa<<1);
                }
                c/=2;
            }
        }
        else {
            for (int j=0; j<5; j++) {
                int aa = a*5 + j;
                int bb = b*5 + j;
                int r = c%2;
                // 둘 중 하나라도 1
                if (r) {
                    addedge(aa<<1, bb<<1|1);
                    addedge(bb<<1, aa<<1|1);
                }
                // 둘 다 0
                else {
                    addedge(aa<<1|1, aa<<1);
                    addedge(bb<<1|1, bb<<1);
                }
                c/=2;
            }
        }
    }

    for (int i=0; i<n; i++) {
        for (int j=0; j<5; j++) {
            int v = i*5 + j;
            if (!visited[v<<1]) dfs(v<<1);
            if (!visited[v<<1|1]) dfs(v<<1|1);
        }
    }

    reverse(all(post));

    for (auto &i : post) {
        if (visited[i]) {
            ++num;
            dfs2(i);
        }
    }

    for (int i=0; i<n; i++) {
        for (int j=0; j<5; j++) {
            int v = i*5 + j;
            if (sccnum[v<<1] == sccnum[v<<1|1]) {
                cout<<0<<'\n';
                return 0;
            }
        }
    }

    vector<vector<int> > res(n, vector<int>(5, -1));

    for (int i=num; i; i--) {

        int t = 0;

        for (auto &j : scc[i]) {
            int v = j/2;
            int q = v/5;
            int r = v%5;
            if (res[q][r] != -1) {
                t = 1;
                break;
            }
        }

        for (auto &j : scc[i]) {
            int v = j/2;
            int q = v/5;
            int r = v%5;
            res[q][r] = j%2==t;
        }
    }

    for (int i=0; i<n; i++) {
        int a = 0;
        for (int j=0; j<5; j++) {
            if (res[i][j]) a += 1<<j;
        }
        cout<<a<<' ';
    }
    cout<<'\n';
    return 0;
}
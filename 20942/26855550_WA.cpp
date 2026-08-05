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

int A[50050][5];

vector<int> adj[500500];
vector<int> rev[500500];
vector<bool> visited(500500);
vector<int> post;
int num;
vector<int> scc[500500];
int sccnum[500500];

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
        if (a==0) memset(A[i], -1, sizeof A[i]);
        else {
            for (int j=0; j<5; j++) {
                A[i][j] = a%2;
                a/=2;
            }
        }
    }
    int m; cin>>m;
    while (m--) {
        char type; int a,b,c; cin>>type>>a>>b>>c;
        if (type == '&') {
            for (int j=0; j<5; j++) {
                int r = c%2;
                // 둘 중 하나는 0
                if (r==0) {
                    int u = a*5 + j;
                    int v = b*5 + j;
                    adj[u<<1|1].pb(v<<1);
                    rev[v<<1].pb(u<<1|1);

                    adj[v<<1|1].pb(u<<1);
                    rev[u<<1].pb(v<<1|1);
                }
                else {
                    if (A[a][j] == 0 || A[b][j] == 0) {
                        cout<<0<<'\n';
                        return 0;
                    }
                    A[a][j] = A[b][j] = 1;
                }
                c/=2;
            }
        }
        else {
            for (int j=0; j<5; j++) {
                int r = c%2;
                if (r==0) {
                    if (A[a][j] == 1 || A[b][j] == 1) {
                        cout<<0<<'\n';
                        return 0;
                    }
                    A[a][j] = A[b][j] = 0;
                }
                // 둘 중 하나는 1
                else {
                    int u = a*5 + j;
                    int v = b*5 + j;
                    adj[u<<1].pb(v<<1|1);
                    rev[v<<1|1].pb(u<<1);
                    adj[v<<1].pb(u<<1|1);
                    rev[u<<1|1].pb(v<<1);
                }
                c/=2;
            }
        }
    }

    for (int i=0; i<n; i++) {
        int a = 5*i + 4;
        int b = 5*i + 3;
        int c = 5*i + 2;
        adj[a<<1|1].pb(b<<1);
        rev[b<<1].pb(a<<1|1);
        adj[a<<1|1].pb(c<<1);
        rev[c<<1].pb(a<<1|1);
    }


    for (int i=0; i<n; i++) {
        for (int j=0; j<5; j++) {
            if (A[i][j] != -1) continue;
            int v = 5*i + j;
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
            if (A[i][j] != -1) continue;
            int v = 5*i + j;
            if (sccnum[v<<1] == sccnum[v<<1|1]) {
                cout<<0<<'\n';
                return 0;
            }
        }
    }

    for (int i=1; i<=num; i++) {
        for (auto &j : scc[i]) {
            int v = j/2;
            int r = v % 5;
            int q = v / 5;
            if (A[r][q] != -1) continue;
            if (j&1) {
                A[r][q] = 0;
            }
            else {
                A[r][q] = 1;
            }
        }
    }

    for (int i=1; i<=n; i++) {
        int a = 0;
        for (int j=0; j<5; j++) {
            if (A[i][j]) a += (1<<j);
        }
        cout<<a<<' ';
    }

    cout<<'\n';

    return 0;
}
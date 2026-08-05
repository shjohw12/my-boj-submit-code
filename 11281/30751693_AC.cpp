#include<bits/stdc++.h>
using namespace std;
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


vector<int> adj[20020];
vector<int> rev[20020];

vector<int> post;

bool vis[20020];

void getpost(int cur) {
    vis[cur] = 1;
    for (auto nxt : rev[cur]) {
        if (!vis[nxt]) getpost(nxt);
    }
    post.push_back(cur);
}

vector<int> scc[20020];
int sccinv[20020];
int scc_num = 0;

void getscc(int cur) {
    vis[cur] = 0;
    scc[scc_num].push_back(cur);
    sccinv[cur] = scc_num;

    for (auto nxt : adj[cur]) {
        if (vis[nxt]) {
            getscc(nxt);
        }
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,M; cin>>n>>M;

    while (M--) {
        int a,b; cin>>a>>b;
        if (a > 0) a <<= 1;
        else a = (-a)<<1 | 1;

        if (b > 0) b <<= 1;
        else b = (-b)<<1 | 1;

        adj[a^1].push_back(b);
        adj[b^1].push_back(a);

        rev[b].push_back(a^1);
        rev[a].push_back(b^1);
    }

    for (int i=1<<1; i<=(n<<1|1); i++) {
        if (!vis[i]) getpost(i);
    }

    reverse(all(post));

    for (auto i : post) {
        if (vis[i]) {
            ++scc_num;
            getscc(i);
        }
    }

    for (int i=1; i<=n; i++) {
        if (sccinv[i<<1] == sccinv[i<<1|1]) {
            cout<<0<<'\n';
            return 0;
        }
    }

    vector<int> res(n+5, -1);

    for (int i=scc_num; i; i--) {
        for (auto j : scc[i]) {
            if (~res[j/2]) continue;
            res[j/2] = j & 1;
        }
    }

    cout<<1<<'\n';
    for (int i=1; i<=n; i++) cout<<res[i]<<' ';
    cout<<'\n';

    return 0;
}
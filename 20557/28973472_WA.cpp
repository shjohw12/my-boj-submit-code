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

using ti = tuple<int,int,int>;

vector<ti> adj[100100];
int dist[100100];
int par[100100];
int par_w[100100];
int pre[100100];
int num;

vector<int> cycle;

void dfs(int cur, int pedge=-1) {
    pre[cur] = ++num;

    for (auto &[w, nxt, edgeidx] : adj[cur]) {
        if (edgeidx == pedge) continue;
        if (!pre[nxt]) {
            dist[nxt] = dist[cur] ^ w;
            par_w[nxt] = w;
            par[nxt] = cur;
            dfs(nxt, edgeidx);
        }
        else if (pre[nxt] < pre[cur]) {
            cycle.push_back(w ^ dist[cur] ^ dist[nxt]);
        }
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m,q; cin>>n>>m>>q;

    for (int i=1; i<=m; i++) {
        int a,b,w; cin>>a>>b>>w;
        if (a == b) {
            cycle.push_back(w);
            continue;
        }
        adj[a].push_back(ti(w, b, i));
        adj[b].push_back(ti(w, a, i));
    }

    dfs(1);

    vector<int> basis;

    for (auto &i : cycle) {
        int cur = i;

        for (auto &j : basis) {
            if ((cur^j) < cur) {
                cur ^= j;
            }
        }

        if (cur) {
            basis.push_back(cur);
        }
    }

    sort(all(basis), greater<int>());


    for (int i=2; i<=n; i++) {
        dist[i] ^= dist[i-1];
    }



    while (q--) {
        int a,b; cin>>a>>b;



        if ((b-a)*(b-a+1)/2%2==0) {
            cout<<0<<'\n';
            continue;
        }

        int d = (b-a)%2 == 0 ? 0 : dist[b] ^ dist[a-1];

        bool od = ( (b-a)*(b-a+1)/2 ) & 1;

        for (auto &i : basis) {
            if (od) {
                if (!(d & (1LL<<(__lg(i))))) {
                    d ^= i;
                }
            }
            else {
                if ((d & (1LL<<(__lg(i))))) {
                    d ^= i;
                }
            }
        }

        cout<<d<<'\n';
    }

    return 0;
}
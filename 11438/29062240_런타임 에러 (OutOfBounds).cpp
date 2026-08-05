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

const int N = 100100;

vector<int> adj[N];

// x의 서브트리
// in[x] ~ out[x]

// x에서 y까지의 경로 (in[x] < in[y])
// LCA가 x이면
// in[x] ~ in[y]
// 그렇지 않으면
// end[x] ~ in[y], LCA는 따로 처리

pi euler[__lg(N<<1)][N<<1];
int in[N];
int out[N];
int num;

int par[N];
int lv[N];

void dfs(int cur) {
    euler[0][++num] = pi(lv[cur], cur);
    in[cur] = num;

    for (auto &nxt : adj[cur]) {
        if (nxt == par[cur]) continue;
        par[nxt] = cur;
        lv[nxt] = lv[cur] + 1;
        dfs(nxt);
    }

    euler[0][++num] = pi(lv[cur], cur);
    out[cur] = num;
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
    for (int i=1; i<=__lg(num); i++) {
        for (int j=1; j+(1<<i-1)<=num; j++) {
            euler[i][j] = min(euler[i-1][j], euler[i-1][j+(1<<i-1)]);
        }
    }

    auto minq = [&](int a, int b) {
        int x = __lg(b-a);
        return min(euler[x][a], euler[x][b-(1<<x)+1]).y;
    };

    int q; cin>>q;
    while (q--) {
        int a,b; cin>>a>>b;
        if (in[a] > in[b]) swap(a,b);
        if (out[a] >= out[b]) {
            cout<<a<<'\n';
        }
        else {
            int res = par[minq(out[a], in[b])];
            if (res == 0) res = 1;
            cout<<res<<'\n';
        }
    }


    return 0;
}
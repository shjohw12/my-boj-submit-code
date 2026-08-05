#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int n,m;
vector<int> adj[100100];
int L[100100];
ll res = 0;

priority_queue<int> pq[100100];
int sum[100100];

void dfs(int cur) {

    for (auto &nxt : adj[cur]) {
        dfs(nxt);
        if (sz(pq[cur]) < sz(pq[nxt])) {
            swap(pq[cur], pq[nxt]);
            swap(sum[cur], sum[nxt]);
        }

        while (sz(pq[nxt])) {
            pq[cur].push(pq[nxt].top());
            sum[cur] += pq[nxt].top();
            pq[nxt].pop();
        }
    }

    while (sum[cur] > m) {
        sum[cur] -= pq[cur].top();
        pq[cur].pop();
    }

    res = max(res, ll(sz(pq[cur]))*(L[cur]));
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    cin>>n>>m;
    for (int i=1; i<=n; i++) {
        int p,c; cin>>p>>c>>L[i];
        adj[p].push_back(i);
        if (c <= m) {
            pq[i].push(c);
            sum[i] = c;
        }
    }

    dfs(1);
    cout<<res<<'\n';

    return 0;
}
#include<bits/stdc++.h>
using namespace std;
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int N = 100100;

int dp[N];
map<int,vector<pi>> adj[N];
map<int,int> dp2[N];
map<int,int> psum[N];


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n,m; cin>>n>>m;

    while (m--) {
        int a,b,c,p; cin>>a>>b>>c>>p;
        adj[a][c].push_back(pi(p, b));
        psum[a][c] += p;
        adj[b][c].push_back(pi(p, a));
        psum[b][c] += p;
    }

    using ti = tuple<int,int,int>;

    priority_queue<ti,vector<ti>,greater<ti>> pq;

    memset(dp, 0x3f, sizeof(dp));

    pq.push(ti(dp[1] = 0, 1, 0));

    while (sz(pq)) {
        auto [curd, cur, color] = pq.top(); pq.pop();
        if (color) {
            if (dp2[cur][color] != curd) continue;
        }
        else {
            if (dp[cur] != curd) continue;
        }

        if (color) {
            for (auto [w, nxt] : adj[cur][color]) {
                if (dp[nxt] > curd + psum[cur][color] - w) {
                    pq.push(ti(dp[nxt] = curd + psum[cur][color] - w, nxt, 0));
                }
            }
        }
        else {
            for (auto &[nxtcolor, v] : adj[cur]) {
                for (auto [w, nxt] : v) {
                    if (dp[nxt] > curd + psum[cur][nxtcolor] - w) {
                        pq.push(ti(dp[nxt] = curd + psum[cur][nxtcolor] - w, nxt, 0));
                    }
                    if (dp2[nxt].count(nxtcolor) == 0 || dp2[nxt][nxtcolor] > curd) {
                        pq.push(ti(dp2[nxt][nxtcolor] = curd, nxt, nxtcolor));
                    }
                    if (dp[nxt] > curd + w) {
                        pq.push(ti(dp[nxt] = curd + w, nxt, 0));
                    }
                }
            }
        }
    }

    int res = dp[n];
    if (res == inf) res = -1;

    cout<<res<<'\n';


    return 0;
}
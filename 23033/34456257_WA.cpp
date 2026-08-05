#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



using Z = tuple<int, int, int>;

vector<Z> adj[20020];
int dist[20020];


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n, m; cin >> n >> m;
    while (m--) {
        int a, b, c, d; cin >> a >> b >> c >> d;
        adj[a].emplace_back(c, d, b);
        adj[b].emplace_back(c, d, a);
    }


    memset(dist, 0x3f, sizeof(dist));
    dist[1] = 0;

    priority_queue<pi, vector<pi>, greater<pi>> pq;
    pq.emplace(0, 1);

    while (sz(pq)) {
        auto [curd, cur] = pq.top(); pq.pop();
        if (dist[cur] != curd) {
            continue;
        }

        for (auto [t, w, nxt] : adj[cur]) {

            int curt = (curd + w - 1) / w * w;

            if (dist[nxt] > curt + t) {
                dist[nxt] = curt + t;
                pq.emplace(dist[nxt], nxt);
            }

        }
    }


    cout << dist[n] << '\n';





    return 0;
}
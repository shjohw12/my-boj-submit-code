#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e3+5;
const int inf = 1e9;

vector <pii> adj[N], rev[N];
pii dist[N], rdist[N];
queue <int> q;
bitset<N> inq;
int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    while (m--) {
        int a, b, c;
        scanf("%d%d%d", &a,&b,&c);
        adj[a].pb({c, b});
        rev[b].pb({c, a});
    }
    dist[1] = {0, 0};
    inq[1] = true;
    q.push(1);
    while (q.size()) {
        int cur = q.front();
        q.pop();
        inq[cur] = false;
        for (pii next : adj[cur]) {
            int d = next.fi, vtx = next.se;
            if (vtx == 1) continue;
            if (d+dist[cur].fi > dist[vtx].fi) {
                dist[vtx] = {d+dist[cur].fi, cur};
                if (!inq[vtx]) {
                    inq[vtx] = true;
                    q.push(vtx);
                }
            }
        }
    }
    rdist[1] = {0, 0};
    inq[1] = true;
    q.push(1);
    while (q.size()) {
        int cur = q.front();
        q.pop();
        inq[cur] = false;
        for (pii next : rev[cur]) {
            int d = next.fi, vtx = next.se;
            if (vtx == 1) continue;
            if (d+rdist[cur].fi > rdist[vtx].fi) {
                rdist[vtx] = {d+rdist[cur].fi, cur};
                if (!inq[vtx]) {
                    inq[vtx] = true;
                    q.push(vtx);
                }
            }
        }
    }
    int maxdist = 0, maxvtx;
    for (int i=2; i<=n; i++) {
        if (dist[i].fi + rdist[i].fi > maxdist) {
            maxdist = dist[i].fi + rdist[i].fi;
            maxvtx = i;
        }
    }
    stack <int> st;
    int curvtx = maxvtx;
    while (curvtx != 1) {
        st.push(curvtx);
        curvtx = dist[curvtx].se;
    }
    curvtx = rdist[maxvtx].se;
    while (curvtx != 1) {
        q.push(curvtx);
        curvtx = rdist[curvtx].se;
    }
    printf("%d\n1 ", maxdist);
    while (st.size()) {
        printf("%d ", st.top());
        st.pop();
    }
    while (q.size()) {
        printf("%d ", q.front());
        q.pop();
    }
    printf("1");
    return 0;
}
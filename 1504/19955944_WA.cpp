#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 805;
const int inf = 1e8;

struct path {
    int dist, vtx;
    bool v1, v2;
};

struct cmp {
    bool operator()(path p1, path p2) {
        return p1.dist > p2.dist;
    }
};

vector <pii> g[nsize];
path d[nsize]; // from 1
path d1[nsize]; // from v1
path d2[nsize]; // from v2
priority_queue < path, vector <path>, cmp > pq;


int main() {
    int n, e;
    scanf("%d%d", &n,&e);
    while (e--) {
        int a, b, c;
        scanf("%d%d%d", &a,&b,&c);
        g[a].pb({c, b});
        g[b].pb({c, a});
    }
    int v1, v2;
    scanf("%d%d", &v1,&v2);
    for (int i = 1; i <= n; i++) {
        d[i] = d1[i] = d2[i] = {inf, i, false, false};
    }
    pq.push(d[1] = {0, 1, (v1 == 1), (v2 == 1)});
    while (!pq.empty()) {
        path pa = pq.top();
        pq.pop();
        if (pa.dist <= d[pa.vtx].dist) {
            for (pii p : g[pa.vtx]) {
                if (pa.dist + p.fi < d[p.se].dist) {
                    d[p.se].dist = pa.dist + p.fi;
                    pq.push({d[p.se].dist, p.se, (pa.v1 || p.se == v1),
                    (pa.v2 || p.se == v2)});
                }
            }
        }
    }
    if (d[n].dist == inf) {
        printf("-1");
        return 0;
    }
    if (d[n].v1 && d[n].v2) {
        printf("%d", d[n].dist);
        return 0;
    }
    pq.push(d1[v1] = {0, v1, true, false});
    while (!pq.empty()) {
        path pa = pq.top();
        pq.pop();
        if (pa.dist <= d1[pa.vtx].dist) {
            for (pii p : g[pa.vtx]) {
                if (pa.dist + p.fi < d1[p.se].dist) {
                    d1[p.se].dist = pa.dist + p.fi;
                    pq.push({d[p.se].dist, p.se, pa.v1,
                    (pa.v2 || p.se == v2)});
                }
            }
        }
    }
    pq.push(d2[v2] = {0, v2, false, true});
    while (!pq.empty()) {
        path pa = pq.top();
        pq.pop();
        if (pa.dist <= d2[pa.vtx].dist) {
            for (pii p : g[pa.vtx]) {
                if (pa.dist + p.fi < d2[p.se].dist) {
                    d2[p.se].dist = pa.dist + p.fi;
                    pq.push({d[p.se].dist, p.se, (pa.v1 || p.se == v1),
                    pa.v2});
                }
            }
        }
    }
    int res = inf;
    if (d[v1].v2) {
        res = min(res, d[v1].dist + d1[n].dist);
    }
    else if (d[v2].v1) {
        res = min(res, d[v2].dist + d2[n].dist);
    }
    else {
        if (d1[n].v2) {
            res = min(res, d[v1].dist + d1[n].dist);
        }
        else {
            res = min(res, d[v1].dist + d1[v2].dist + d2[n].dist);
        }
        if (d2[n].v1) {
            res = min(res, d[v2].dist + d2[n].dist);
        }
        else {
            res = min(res, d[v2].dist + d2[v1].dist + d1[n].dist);
        }
    }
    printf("%d", (res == inf) ? -1 : res);
    return 0;
}
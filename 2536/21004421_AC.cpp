#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <pll, pll> pp;
const int N = 5005;
pll operator-(pll p1, pll p2) { return {p1.fi-p2.fi , p1.se-p2.se}; }

ll ccw(pll a, pll b, pll c) {
    ll dir = (b-a).fi*(c-a).se - (c-a).fi*(b-a).se;
    if (dir > 0) return 1;
    if (dir < 0) return -1;
    return 0;
}

bool cross(pp p1, pp p2) {
    ll tmp[2] = {ccw(p1.fi, p1.se, p2.fi) * ccw(p1.fi, p1.se, p2.se),
    ccw(p2.fi, p2.se, p1.fi) * ccw(p2.fi, p2.se, p1.se)};
    if (!tmp[0] && !tmp[1]) {
        if (p1.fi > p1.se) swap(p1.fi, p1.se);
        if (p2.fi > p2.se) swap(p2.fi, p2.se);
        return p1.se >= p2.fi && p2.se >= p1.fi;
    }
    return tmp[0] <= 0 && tmp[1] <= 0;
}

bool pcross(pp line, pll point) {
    if (line.fi.fi == line.se.fi) {
        if (point.fi != line.fi.fi) return false;
        if (line.fi.se > line.se.se) swap(line.fi.se, line.se.se);
        if (line.fi.se <= point.se && point.se <= line.se.se) return true;
        return false;
    }
    if (point.se != line.fi.se) return false;
    if (line.fi.fi > line.se.fi) swap(line.fi.fi, line.se.fi);
    if (line.fi.fi <= point.fi && point.fi <= line.se.fi) return true;
    return false;
}

pp A[N];
vector <int> adj[N];
bitset<N> dst, visited;
queue <pii> q;

int main() {
    int a,b,n;
    scanf("%d%d%d", &a,&b,&n);
    for (int i=1; i<=n; i++) {
        int num;
        ll x1, y1, x2, y2;
        scanf("%d%lld%lld%lld%lld", &num,&x1,&y1,&x2,&y2);
        A[num] = {{x1, y1}, {x2,y2}};
    }
    ll x1, y1, x2, y2;
    scanf("%lld%lld%lld%lld", &x1,&y1,&x2,&y2);
    pll spoint = {x1, y1}, dpoint = {x2, y2};
    for (int i=1; i<=n; i++) {
        if (pcross(A[i], spoint)) {
            visited[i] = true;
            q.push({i, 1});
        }
        if (pcross(A[i], dpoint)) dst[i] = true;
        for (int j=i+1; j<=n; j++) {
            if (cross(A[i], A[j])) {
                adj[i].pb(j);
                adj[j].pb(i);
            }
        }
    }
    while (q.size()) {
        pii cur = q.front();
        if (dst[cur.fi]) {
            printf("%d\n", cur.se);
            return 0;
        }
        q.pop();
        for (int next : adj[cur.fi]) {
            if (!visited[next]) {
                visited[next] = true;
                q.push({next, cur.se+1});
            }
        }
    }
    return 0;
}
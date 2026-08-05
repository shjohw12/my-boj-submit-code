#include<bits/stdc++.h>
// #define int ll
#define double long double
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

pi operator+(pi p1, pi p2) { return pi(p1.x+p2.x, p1.y+p2.y); }
pi operator-(pi p1, pi p2) { return pi(p1.x-p2.x, p1.y-p2.y); }
int dot(pi p1, pi p2) { return p1.x*p2.x + p1.y*p2.y; }
int det(pi p1, pi p2) { return p1.x*p2.y - p1.y*p2.x; }

pi A[505];
vector<int> adj[505];

int angle(pi a, pi b, pi c) {
    int d = dot(a-b, c-b);
    return d < 0 ? -1 : d > 0;
}
double dist(pi a, pi b) {
    a = a-b;
    return sqrt(dot(a, a));
}


double height(pi a, pi b, pi c) {
    if (angle(a,b,c) == -1) {
        return dist(a,b);
    }
    if (angle(a,c,b) == -1) {
        return dist(a,c);
    }
    return abs(det(b-a, c-a)) / dist(b,c);
}


pi par[505][505];
int rnk[505][505];
double up[505][505];

pi Find(pi p) {
    while (par[p.x][p.y] != pi(p.x, p.y)) p = par[p.x][p.y];
    return p;
}

void Union(pi st, pi en, double w) {
    st = Find(st), en = Find(en);
    if (st == en) return;
    if (rnk[st.x][st.y] > rnk[en.x][en.y]) swap(st, en);
    par[st.x][st.y] = en;
    up[st.x][st.y] = w;
    if (rnk[st.x][st.y] == rnk[en.x][en.y]) rnk[en.x][en.y]++;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);

    using _edge = tuple<double,pi,pi>;


    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i].x>>A[i].y;
    int m; cin>>m;
    while (m--) {
        int a,b; cin>>a>>b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<_edge> edge;

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            if (i == j) continue;

            par[i][j] = pi(i, j);

            for (auto &nxt : adj[i]) {
                if (nxt == j) continue;
                edge.push_back(_edge(height(A[j], A[i], A[nxt]), pi(i,j), pi(nxt,j)));
            }

            for (auto &nxt : adj[j]) {
                if (nxt == i) continue;
                edge.push_back(_edge(height(A[i], A[j], A[nxt]), pi(i,j), pi(i,nxt)));
            }

        }
    }

    sort(all(edge), greater<_edge>());


    for (auto &[w, st, en] : edge) {
        Union(st, en, w);
    }



    int q; cin>>q;
    while (q--) {
        int a,b; cin>>a>>b;
        pi st = pi(a,b), en = pi(b,a);
        double res = 1e18;
        while (st != en) {
            if (up[st.x][st.y] < up[en.x][en.y]) swap(st, en);
            res = min(res, up[st.x][st.y]);
            st = par[st.x][st.y];
        }
        cout<<res<<'\n';
    }
    return 0;
}
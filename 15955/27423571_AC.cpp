#include<bits/stdc++.h>
// #define int long long
#define double long double
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int root[250250];

int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

void Union(int a, int b) {
    a = Find(a), b = Find(b);
    if (a != b) root[a] = b;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);
    int n,q; cin>>n>>q;
    for (int i=0; i<n; i++) root[i] = i;
    vector<pi> X(n),Y(n);
    for (int i=0; i<n; i++) {
        int x,y; cin>>x>>y;
        X[i] = pi(x,i);
        Y[i] = pi(y,i);
    }
    sort(all(X)); sort(all(Y));
    using ti = tuple<int,int,int>;
    set<ti> xadj, yadj;
    for (int i=0; i<n-1; i++) {
        xadj.insert(ti(X[i+1].x - X[i].x, X[i].y, X[i+1].y));
        yadj.insert(ti(Y[i+1].x - Y[i].x, Y[i].y, Y[i+1].y));
    }
    using qi = tuple<int,int,int,int>;
    vector<qi> query(q);
    for (int i=0; i<q; i++) {
        int a,b,hp; cin>>a>>b>>hp;
        query[i] = qi(hp,a,b,i);
    }
    sort(all(query));
    vector<bool> res(250250);
    for (auto &[hp,a,b,idx] : query) {
        --a; --b;
        auto it = xadj.begin();
        while (it != xadj.end()) {
            auto [d,le,ri] = *it;
            if (d <= hp) {
                Union(le, ri);
                it = xadj.erase(it);
            }
            else break;
        }
        it = yadj.begin();
        while (it != yadj.end()) {
            auto [d,le,ri] = *it;
            if (d <= hp) {
                Union(le, ri);
                it = yadj.erase(it);
            }
            else break;
        }
        res[idx] = Find(a)==Find(b) ? 1 : 0;
    }
    for (int i=0; i<q; i++) cout<<(res[i]?"YES":"NO")<<'\n';
    return 0;
}
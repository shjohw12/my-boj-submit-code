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

pi query[100100];
int le[100100];
int ri[100100];
pi res[100100];
int root[100100];
int vtx[100100];

int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

void Union(int x, int y) {
    x = Find(x), y = Find(y);
    if (x != y) {
        root[x] = y;
        vtx[y] += vtx[x];
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;
    using ti = tuple<int,int,int>;
    vector<ti> edge(m);
    for (auto &[C,a,b] : edge) cin>>a>>b>>C;
    sort(all(edge));

    int q; cin>>q;
    fill(le+1, le+q+1, 1);
    fill(ri+1, ri+q+1, m);

    for (int i=1; i<=q; i++) {
        cin>>query[i].x>>query[i].y;
    }

    while (1) {
        vector<int> v[100100];
        bool fin = 1;
        for (int i=1; i<=q; i++) {
            if (le[i] <= ri[i]) {
                fin = 0;
                v[le[i]+ri[i]>>1].push_back(i);
            }
        }

        if (fin) break;


        for (int i=1; i<=n; i++) {
            root[i] = i;
            vtx[i] = 1;
        }

        for (int i=0; i<m; i++) {
            auto [C,a,b] = edge[i];
            Union(a,b);

            // 중간값 i+1인 쿼리들
            for (auto &j : v[i+1]) {
                // j번 쿼리
                int fx = Find(query[j].x), fy = Find(query[j].y);

                if (fx == fy) {
                    ri[j] = i;
                    res[j] = pi(C, vtx[fx]);
                }
                else {
                    le[j] = i+2;
                }
            }
        }
    }

    for (int i=1; i<=q; i++) {
        if (!res[i].x) cout<<-1<<'\n';
        else cout<<res[i].x<<' '<<res[i].y<<'\n';
    }

    return 0;
}
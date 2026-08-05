#include<bits/stdc++.h>
#define int long long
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

int root[50050];
set<int> se[50050][3];


int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,k; cin>>n>>k;
    for (int i=1; i<=n; i++) {
        root[i] = i;
        se[i][0].insert(i);
    }
    int res = 0;
    while (k--) {
        int t,x,y; cin>>t>>x>>y;
        if (x<1 || x>n || y<1 || y>n) {
            ++res;
            continue;
        }
        int fx = Find(x), fy = Find(y);
        if (t==1) {
            if (fx == fy) {
                for (int i=0; i<3; i++) {
                    int cnt = se[fx][i].count(x) + se[fx][i].count(y);
                    if (cnt&1) {
                        ++res;
                        break;
                    }
                }
            }
            else {
                int st,en;
                int szx=0, szy=0;
                for (int i=0; i<3; i++) {
                    szx += sz(se[fx][i]);
                    szy += sz(se[fy][i]);
                    if (se[fx][i].count(x)) st=i;
                    if (se[fy][i].count(y)) en=i;
                }
                if (szx < szy) {
                    for (int i=0; i<3; i++) {
                        se[fy][(i+en)%3].insert(all(se[fx][(i+st)%3]));
                        se[fx][(i+st)%3].clear();
                    }
                    root[fx] = fy;
                }
                else {
                    for (int i=0; i<3; i++) {
                        se[fx][(i+st)%3].insert(all(se[fy][(i+en)%3]));
                        se[fy][(i+en)%3].clear();
                    }
                    root[fy] = fx;
                }
            }
        }
        else {
            if (fx == fy) {
                int st,en;
                for (int i=0; i<3; i++) {
                    if (se[fx][i].count(x)) st=i;
                    if (se[fx][i].count(y)) en=i;
                }
                if (en != (st+1)%3) {
                    ++res;
                }
            }
            else {
                int st,en;
                int szx=0, szy=0;
                for (int i=0; i<3; i++) {
                    szx += sz(se[fx][i]);
                    szy += sz(se[fy][i]);
                    if (se[fx][i].count(x)) st=i;
                    if (se[fy][i].count(y)) en=i;
                }
                if (szx < szy) {
                    for (int i=0; i<3; i++) {
                        se[fy][(i+en-1+3)%3].insert(all(se[fx][(i+st)%3]));
                        se[fx][(i+st)%3].clear();
                    }
                    root[fx] = fy;
                }
                else {
                    for (int i=0; i<3; i++) {
                        se[fx][(i+st+1)%3].insert(all(se[fy][(i+en)%3]));
                        se[fy][(i+en)%3].clear();
                    }
                    root[fy] = fx;
                }
            }
        }
    }
    cout<<res<<'\n';
    return 0;
}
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

pi sz[505];
vector<string> A[505];
char res[1010][1010];
set<int> se[1010];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);
    int n,m; cin>>n>>m;
    for (int i=0; i<n; i++) {
        for (int j=0; j<m; j++) se[i].insert(j);
    }
    int k; cin>>k;
    for (int i=1; i<=k; i++) {
        int h,w; cin>>h>>w;
        A[i].resize(h);
        for (auto &j : A[i]) cin>>j;
    }
    memset(res, '.', sizeof res);
    int q; cin>>q;
    using ti = tuple<int,int,int>;
    vector<ti> query(q);
    for (auto &[num,ro,co] : query) cin>>num>>ro>>co;
    reverse(all(query));
    for (auto &[num,ro,co] : query) {
        int h = sz(A[num]);
        int w = sz(A[num][0]);
        for (int i=ro; i<ro+h; i++) {
            auto it = se[i].lower_bound(co);
            while (it != se[i].end() && *it < co+w) {
                res[i][*it] = A[num][i-ro][*it-co];
                it = se[i].erase(it);
            }
        }
    }
    for (int i=0; i<n; i++) {
        for (int j=0; j<m; j++) cout<<res[i][j];
        cout<<'\n';
    }
    return 0;
}
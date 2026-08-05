#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;
    vector<vector<int>> v(n, vector<int>(m));
    for (auto &i : v) {
        for (auto &j : i) cin>>j;
    }

    vector<int> wp;
    for (int i=0; i<n; i++) {
        for (int j=0; j<m; j++) {
            int a; cin>>a;
            if (a == 1) {
                wp.push_back(i*m + j);
            }
        }
    }

    vector<int> root(n*m);

    function<int(int)> Find = [&](int x) {
        return root[x] == x ? x : root[x] = Find(root[x]);
    };

    auto Union = [&](int x, int y) {
        x = Find(x), y = Find(y);
        if (x != y) {
            root[x] = y;
        }
    };

    int here = -1;
    for (int le=0,ri=1e9; le<=ri;) {
        int mid = (le+ri)/2;
        iota(all(root), 0);
        for (int i=0; i<n; i++) {
            for (int j=0; j<m; j++) {
                if (i < n-1) {
                    if (abs(v[i][j] - v[i+1][j]) <= mid) {
                        Union(i*m + j, i*m + j + m);
                    }
                }
                if (j < m-1) {
                    if (abs(v[i][j] - v[i][j+1]) <= mid) {
                        Union(i*m + j, i*m + j + 1);
                    }
                }
            }
        }

        bool yes = 1;
        if (sz(wp)) {
            int a = Find(wp[0]);
            for (int i=1; i<sz(wp); i++) {
                if (a != Find(wp[i])) {
                    yes = 0;
                    break;
                }
            }
        }

        if (yes) {
            here = mid;
            ri = mid-1;
        }
        else {
            le = mid+1;
        }
    }

    cout<<here<<'\n';


    return 0;
}
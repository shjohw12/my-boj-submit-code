#include<bits/stdc++.h>
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    int n; scanf("%d", &n);
    vector<int> v(n);
    for (int i=0; i<n; i++) scanf("%1d", &v[i]);
    vector<vector<int> > u;
    u.pb(vector<int>(1, 0));
    u.pb(vector<int>(1, 1));


    for (int i=1; i<n; i++) {
        vector<vector<int> > t(1<<(i+1), vector<int>());
        for (int j=0; j<1<<i; j++) {
            t[j] = vector<int>(1, j%2==1);
            t[(1<<i)+j] = vector<int>(1, j%2==0);
            t[j].insert(t[j].end(), all(u[j]));
            t[(1<<i)+j].insert(t[(1<<i)+j].end(), all(u[j]));
        }
        u = t;
    }

    for (auto &i : u) {

        for (int j=0; j<n; j++) {
            printf("%d", v[j]^i[j]);
        }
        printf("\n");
    }

    return 0;
}
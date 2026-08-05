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
        vector<vector<int> > t;
        int b = 0;
        for (int j=0; j<1<<i; j+=2) {
            t.pb(vector<int>(1, b));
            b^=1;
            t.back().insert(t.back().end(), all(u[j]));
            t.pb(vector<int>(1, b));
            t.back().insert(t.back().end(), all(u[j+1]));
            t.pb(vector<int>(1, b));
            b^=1;
            t.back().insert(t.back().end(), all(u[j]));
            t.pb(vector<int>(1, b));
            b^=1;
            t.back().insert(t.back().end(), all(u[j+1]));
        }
        t.swap(u);
    }

    // int cnt = 0;
    // for (int i=0; i<(1<<n)-1; i++) {
    //     for (int j=0; j<n; j++) {
    //         if (u[i][j] == u[i+1][j]) {
    //             printf("%d %d\n", i, j);
    //             ++cnt;
    //         }
    //     }
    // }
    // printf("fdsf%d\n", cnt);

    for (auto &i : u) {
        for (int j=0; j<n; j++) {
            printf("%d", v[j]^i[j]);
        }
        printf("\n");
    }

    return 0;
}
#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

vector<int> v(12);
bool chk[15][15];

bool inline f(int i1, int i2) {
    return chk[min(v[i1], v[i2])][max(v[i1], v[i2])];
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    for (int i=1; i<=12; i++) {
        int a,b; cin>>a>>b;
        if (a>b) swap(a,b);
        chk[a][b] = 1;
    }
    iota(all(v), 1);
    do {
        int cnt = 0;
        for (int i=1; i<=12; i++) {
            cnt += chk[v[0]][i];
        }
        if (cnt != 1) continue;
        if (!f(0,1)) continue;
        if (!f(1,2)) continue;
        if (!f(2,6)) continue;
        if (!f(5,6)) continue;
        if (!f(6,7)) continue;
        if (!f(7,8)) continue;
        if (!f(3,8)) continue;
        if (!f(2,3)) continue;
        if (!f(3,4)) continue;
        if (!f(8,9)) continue;
        if (!f(9,10)) continue;
        if (!f(10,11)) continue;
        cout<<v[6]<<'\n';
        return 0;
    } while (next_permutation(all(v)));
    assert(0);
    return 0;
}
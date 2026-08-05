#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int d(int x, int y, int x1, int y1) {
    return (x1-x)*(x1-x) + (y1-y)*(y1-y);
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int x1,y1,x2,y2; cin>>x1>>y1>>x2>>y2;
        int n; cin>>n;
        int res = 0;
        for (int i=1; i<=n; i++) {
            int x,y,r; cin>>x>>y>>r;
            int d1 = d(x, y, x1, y1);
            int d2 = d(x, y, x2, y2);
            if (d1 > r*r && d2 < r*r) res++;
            else if (d1 < r*r && d2 > r*r) res++;
        }
        cout<<res<<'\n';
    }
    return 0;
}
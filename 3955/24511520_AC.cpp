#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

int eea(int a, int b, int &x, int &y) {
    if (!b) {
        x=1, y=0;
        return a;
    }
    int g = eea(b, a%b, x, y);
    y = x-(x=y)*(a/b);
    return g;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int k,c; cin>>k>>c;
        int x,y;
        int g = eea(c,k,x,y);
        if (g != 1) {
            cout<<"IMPOSSIBLE\n";
            continue;
        }
        int t;
        if (1+y>=0) t = (1+y)/c + ( (1+y)%c ? 1 : 0 );
        else t = (1+y)/c;
        int res = x+t*k;
        if (res <= 0 || res > 1000000000) cout<<"IMPOSSIBLE\n";
        else cout<<res<<'\n';
    }
    return 0;
}
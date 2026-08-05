#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int m; cin>>m;
    int b = 0;
    while (m--) {
        string s; cin>>s;
        if (s=="add") {
            int x; cin>>x;
            b|=(1LL<<x);
        }
        else if (s=="remove") {
            int x; cin>>x;
            b&=~(1LL<<x);
        }
        else if (s=="check") {
            int x; cin>>x;
            cout<<(b&(1LL<<x) ? 1 : 0) <<'\n';
        }
        else if (s=="toggle") {
            int x; cin>>x;
            b^=1LL<<x;
        }
        else if (s=="all") {
            b=-1;
        }
        else {
            b=0;
        }
    }
    return 0;
}
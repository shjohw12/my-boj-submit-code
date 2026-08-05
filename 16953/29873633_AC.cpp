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

    int a,b; cin>>a>>b;
    int res = 1;
    while (a < b) {
        ++res;
        if (b%2 == 0) b/=2;
        else if (b%10 == 1) b/=10;
        else {
            cout<<-1<<'\n';
            return 0;
        }
    }

    cout<<(a == b ? res : -1)<<'\n';

    return 0;
}